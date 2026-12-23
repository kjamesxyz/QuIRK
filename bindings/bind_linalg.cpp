#include <pybind11/pybind11.h>

#include <typeinfo>
#include <cxxabi.h>

#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaVectorDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"
#include "PlayaVectorType.hpp"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaEpetraMatrixOps.hpp"
#include "PlayaEpetraMatrixFactory.hpp"
#include "PlayaEpetraVectorType.hpp"
#include "quirk/tramp_linalg.hpp"

namespace py = pybind11;


static std::string realTypeName(const Playa::LinearOperator<double>& A){
    if (A.ptr().is_null()) return "<empty handle>";

    const auto& obj = *A.ptr();
    const char* mangled = typeid(obj).name();

    int status = 0;
    char* readable = abi::__cxa_demangle(mangled, nullptr, nullptr, &status);

    std::string result = (status == 0 && readable) ? readable : mangled;

    std::free(readable);

    return result;
}


static Playa::LinearOperator<double> matrixFromCsr(
    int nRows,
    int nCols,
    py::array_t<int, py::array::c_style | py::array::forcecast> indptr,
    py::array_t<int, py::array::c_style | py::array::forcecast> indices,
    py::array_t<double, py::array::c_style | py::array::forcecast> data
){
    Playa::VectorType<double> vecType = new Playa::EpetraVectorType();
    Playa::VectorSpace<double> domain = vecType.createEvenlyPartitionedSpace(Playa::MPIComm::world(), nRows);
    Playa::VectorSpace<double> range = vecType.createEvenlyPartitionedSpace(Playa::MPIComm::world(), nCols);
    // Point into NumPy buffers to avoid overhead
    const int* ip = indptr.data();
    const int* ix = indices.data();
    const double* dv = data.data();

    // Python and its damn -1's
    const int n = static_cast<int>(indptr.size()) - 1;
    auto pfac = vecType.createMatrixFactory(domain, domain);
    auto matFac = Teuchos::rcp_dynamic_cast<Playa::EpetraMatrixFactory>(pfac);
    
    TEUCHOS_TEST_FOR_EXCEPTION(matFac.is_null(), std::runtime_error, "matrix_from_csr(): this backend's factory cannot be confugred by row.");

    // Discover entries
    for (int r = 0; r < n; ++r){
        matFac -> initializeNonzerosInRow(r, ip[r + 1] - ip[r], ix + ip[r]);
    }
    matFac -> finalize();

    // Build the loading interface
    Playa::LinearOperator<double> A = matFac -> createMatrix();
    auto loadable = Teuchos::rcp_dynamic_cast<Playa::LoadableMatrix<double>>(A.ptr());
    TEUCHOS_TEST_FOR_EXCEPTION(loadable.is_null(), std::runtime_error, "Matrix is not loadable.");

    // Load 'em up
    for (int r = 0; r < n; ++r){
        loadable -> addToRow(r, ip[r+1] - ip[r], ix + ip[r], dv + ip[r]);
    }
    // matFac -> finalize(A);
    return A;
}

void bind_matrix(py::module_& m){
    m.def(
        "matrix_from_csr",
        &matrixFromCsr,
        py::arg("nRows"), py::arg("nCols"), py::arg("indptr"), py::arg("indices"), py::arg("data"),
        "Wraps a scipy csr matrix as an Epetra CSR matrix."
    );
}


void bind_diagonal(py::module_& m){
    m.def(
        "diagonal", 
        [](const Playa::LinearOperator<double>& A){
            TEUCHOS_TEST_FOR_EXCEPTION(A.ptr().is_null(), std::runtime_error, "diagonal(): Operator handle is empty.");
            std::cout << "A.ptr() = " << A.ptr() << std::endl;
            TEUCHOS_TEST_FOR_EXCEPTION(
                Teuchos::rcp_dynamic_cast<const Playa::EpetraMatrix>(A.ptr()).is_null(),
                std::runtime_error,
                "diagonal(): Needs an Epetra matrix (not matrix-free or block.)"
            );

            Playa::Vector<double> rtn = Playa::getEpetraDiagonal(A);
            return rtn;
        },
        py::arg("A"),
        "Extracts the diagonal from a playa linearoperator."
    )
    .def(
        "debug_type",
        &realTypeName,
        py::arg("A")
    )
    .def(
        "cpp_type",
        [](const Playa::LinearOperator<double>& A) -> std::string {
            if (A.ptr().is_null()) return "<empty handle>";

            const auto& obj = *A.ptr();

            int status = 0;
            char* readable = abi::__cxa_demangle(typeid(obj).name(), nullptr, nullptr, &status);

            std::string result = (status == 0 && readable) ? readable : typeid(obj).name();

            std::free(readable);

            return result;
        }
    );
}

#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/QuirkyScipy.hpp"

#include "Epetra_CrsMatrix.h"
#include "Epetra_Map.h"
#include "Epetra_SerialComm.h"
#include "PlayaEpetraMatrix.hpp"
#include "PlayaEpetraVectorSpace.hpp"
#include "PlayaLinearOperatorDecl.hpp"
#include "PlayaLinearOperatorBaseDecl.hpp"
#include "PlayaVectorSpaceDecl.hpp"
#include "PlayaVectorSpaceBaseDecl.hpp"

namespace py = pybind11;

namespace quirk {

    __attribute__((visibility("default")))
    LinOp wrapScipyCSR(int nRows, int nCols, const IntArray& indptr, const IntArray& indices, const DoubleArray& data) {

        const int* ptrs = indptr.data();
        const int* inds = indices.data();
        const double* vals = data.data();
        const py::ssize_t nnz = data.size();

        py::gil_scoped_release release;

        // Reserve memory for all the nonzeros
        std::vector<int> rowCounts(nRows);
        for (int i = 0; i < nRows; ++i) {
            rowCounts[i] = ptrs[i+1] - ptrs[i];
        }

        Epetra_SerialComm comm;
        Epetra_Map rangeMap(nRows, 0, comm);
        Epetra_Map domainMap(nCols, 0, comm);

        Teuchos::RCP<Epetra_CrsMatrix> mat = Teuchos::rcp(new Epetra_CrsMatrix(Copy, rangeMap, rowCounts.data(), true));

        // Fill mat with data
        for (int i = 0; i < nRows; ++i) {
            if (rowCounts[i] == 0) continue;
            const int start = ptrs[i];
            mat -> InsertGlobalValues(i, rowCounts[i], vals + start, inds + start);
        }

        // Finalize by adding duplicates
        mat -> FillComplete(domainMap, rangeMap); 

        Teuchos::RCP<VecSpcBase> domainImpl = Teuchos::rcp(new EpVecSpc(Teuchos::rcp(new Epetra_Map(domainMap))));
        Teuchos::RCP<VecSpcBase> rangeImpl = Teuchos::rcp(new EpVecSpc(Teuchos::rcp(new Epetra_Map(rangeMap))));
        VecSpc domain(domainImpl);
        VecSpc range(rangeImpl);

        Teuchos::RCP<LinOpBase> op = Teuchos::rcp(new EpMat(mat, domain, range));
        return LinOp(op);
    }

} // end quirk namespace 

#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

#include "Sundance.hpp"
#include "QuIRKLinearSolverBuilder.hpp"

namespace py = pybind11;
using namespace Sundance;

int main(int argc, char** argv){
    /* Build LinearSolver from QuIRK */
    // Keeps python interpreter going as long as "guard" is alive
    py::scoped_interpreter guard{}; 

    

    try {
        Sundance::init(&argc, &argv);

        // Try a well-built package first
        py::module_ np = py::module_::import("numpy"); 

        // Import quirk
        py::module_ quirk = py::module_::import("quirk");

        // Import quirk.linalg as qla
        py::module_ qla = py::module_::import("quirk.linalg");

        // Build a SundanceFGMRESSolver() from quirk
        py::object pyFGMRESSolver = qla.attr("SundanceFGMRESSolver")();

        // Create the Solver from a QuIRK object
        LinearSolver<double> qSolver = QuIRKLinearSolverBuilder::createQuIRKSolver(pyFGMRESSolver);



        /* Test suite on 1D Laplace problem */
        VectorType<double> vecType = new EpetraVectorType(); 

        MeshType meshType = new BasicSimplicialMeshType();
        MeshSource meshSource = new PartitionedLineMesher(0.0,1.0,16,meshType);
        Mesh mesh = meshSource.getMesh();
        
        CellFilter interior = new MaximalCellFilter();
        CellFilter boundary = new BoundaryCellFilter();

        Expr x = new CoordExpr(0);
        Expr dx = new Derivative(0);

        BasisFamily basis = new Lagrange(1);
        Expr u = new UnknownFunction(basis, "u");
        Expr v = new TestFunction(basis, "v");

        QuadratureFamily quad = new GaussianQuadrature(4);

        Expr wkfrm = Integral(interior, (dx*u)*(dx*v), quad);
        Expr h = new CellDiameterExpr();
        Expr bc = EssentialBC(boundary, v*u/h, quad);
        LinearProblem prob(mesh, wkfrm, bc, v, u, vecType);

        LinearSolver<double> controlSolver = LinearSolverBuilder::createSolver("aztec-ml.xml");

        Expr controlSoln = prob.solve(controlSolver);
        Expr experimentalSoln = prob.solve(qSolver);

        double absErr = L2Norm(mesh, interior, controlSoln - experimentalSoln, quad);
        std::cout << "Error = " << absErr << std::endl;

    } catch (py::error_already_set &e) {
        Out::root() << "Python error: " << e.what() << std::endl;
    }

    
}

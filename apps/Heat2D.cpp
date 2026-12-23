#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

// Testing

#include <quirk/quirk.hpp>
#include "Sundance.hpp"
#include "Teuchos_ParameterList.hpp"
#include "Teuchos_ParameterXMLFileReader.hpp"

namespace py = pybind11;
using namespace Sundance;

Expr uExact(const Expr& r, const Expr& t){
    double pi = 4.0*atan(1.0);
    Expr x = r[0]; 
    Expr y = r[1];
    return cos(2*pi*x)*cos(2*pi*y)*exp(-0.5*t);
}

Expr forcing(const Expr& r, const Expr& t){
    double pi = 4.0*atan(1.0);
    return (8*pi*pi - 0.5)*uExact(r,t);
}

int main(int argc, char** argv){
    py::scoped_interpreter guard{};

    try{
        /* We can add command line arguments to change properties of the problem on run */
        int nx = 16; 
        int ny = 16;
        int nt = 32;
        Sundance::setOption("nx",nx,"Number of elements in x direction.");
        Sundance::setOption("ny",ny,"Number of elements in y direction.");
        Sundance::setOption("nt",nt,"Number of elements in t direction.");

        double tInit = 0.0;
        double tFinal = 1.0;
        Sundance::setOption("ti",tInit,"Initial time");
        Sundance::setOption("tf",tFinal,"Final time");

        /* Initializes Sundance */
        Sundance::init(&argc, &argv);

        /* Building mesh with built-in mesher */
        MeshType meshType = new BasicSimplicialMeshType();
        MeshSource meshSource = new PartitionedRectangleMesher(0.0,1.0,nx,0.0,1.0,ny,meshType);
        Mesh mesh = meshSource.getMesh();

        /* Filtering the mesh to distinguish between interior and boundary */
        CellFilter interior = new MaximalCellFilter();
        CellFilter boundary = new BoundaryCellFilter();

        /* Build coordinate system */
        Expr x = new CoordExpr(0);
        Expr y = new CoordExpr(1);
        Expr r = List(x,y);

        /* Define derivatives */
        Expr dx = new Derivative(0);
        Expr dy = new Derivative(1);
        Expr grad = List(dx,dy);

        /* Define time steps */
        double ht = (tFinal - tInit)/nt; 
        Expr tPrev = new Sundance::Parameter(tInit);
        Expr tNext = new Sundance::Parameter(tInit + ht);

        /* Define the discrete space */
        VectorType<double> vecType = new EpetraVectorType();
        BasisFamily basis = new Lagrange(1);
        DiscreteSpace discSpace(mesh,basis,vecType);

        /* Discretize initial data */
        L2Projector uInitProjector(discSpace, uExact(r,tPrev));
        Expr uInit = uInitProjector.project();
        Expr uPrev = copyDiscreteFunction(uInit);

        /* Build weak form */
        QuadratureFamily quad = new GaussianQuadrature(4);
        Expr u = new UnknownFunction(basis, "u");
        Expr v = new TestFunction(basis, "v");

        Expr heat = Integral(interior, 
            v*(u-uPrev)/ht + 0.5*(grad*v)*(grad*u) + 0.5*(grad*v)*(grad*uPrev) - 0.5*v*forcing(r,tNext) - 0.5*v*forcing(r,tPrev),
        quad);
        Expr bc; 

        Expr uNext = copyDiscreteFunction(uPrev);

        LinearProblem prob(mesh, heat, bc, v, u, vecType);

        Playa::LinearSolver<double> solver = Playa::LinearSolverBuilder::createSolver("belos-ifpack.xml");
        Expr soln = prob.solve(solver);
        Expr soln_norm = L2Norm(mesh, interior, soln, quad);

        // Playa::PreconditionerFactory<double> QuirkIdenPrecFac = quirk::getPreconditionerFactory("Identity");
        // Playa::PreconditionerFactory<double> QuirkJacobiPrecFac = quirk::getPreconditionerFactory("Jacobi");
        
        // Playa::LinearSolver<double> qj_solver = quirk::createSolver(QuirkJacobiPrecFac);
        // Expr qj_soln = prob.solve(qj_solver);

        // Teuchos::ParameterList qi_params = qi_solver.parameters();
        // Out::root() << "qi_params are " << qi_params << std::endl;

        // Teuchos::ParameterList qi_params = qi_solver.parameters(); 
        // Out::root() << "qi_params are " << qi_params << std::endl;

        
        // Expr qsoln = prob.solve(qi_solver);
        // Expr qsoln_norm = L2Norm(mesh, interior, soln, quad);

        

        // Playa::LinearSolver<double> qj_solver = Playa::LinearSolverBuilder::createSolver("belos-ifpack.xml");
        // Teuchos::RCP<Playa::LinearSolverBase<double>> qj_base = qj_solver.ptr();
        // qj_base -> setUserPrec(QuirkJacobiPrecFac);

        
        // Expr qj_soln = prob.solve(qj_solver);
        // Expr qj_soln_norm = L2Norm(mesh, interior, soln, quad);

        // Out::root() << "Norm of solution with control solver: " << soln_norm << std::endl;
        // Out::root() << "Norm of solution with quirky iden solver: " << qsoln_norm << std::endl;
        // Out::root() << "Norm of solution with quirky Jacobi solver: " << qj_soln_norm << std::endl;

        

    } catch (std::exception& e){
        Sundance::handleException(e);
    }
}

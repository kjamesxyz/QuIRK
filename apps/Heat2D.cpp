/*
    This code is an example application one might build in Sundance.
    It solves the 2-dimensional heat equation: u_t - Laplacian(u) = f(t) with homogeneous Neumann boundary conditions (grad(u)*n=0 on boundary).
    For this problem, we are using a manufactured solution of u(t)=cos(2*pi*x)cos(2*pi*y)exp(-0.5*t)
    The initial data is constructed from this exact solution.
*/
#include <pybind11/pybind11.h>
#include <pybind11/embed.h>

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

        /* Construct linear problem */
        Expr uNext = copyDiscreteFunction(uPrev);
        LinearProblem prob(mesh, heat, bc, v, u, vecType);
        LinearOperator<double> sop = prob.getOperator();
        // py::dict params;
        // params["A"] = sop;

        Playa::PreconditionerFactory<double> QuirkyIFactory = quirk::getPreconditionerFactory("identity");
        Playa::Preconditioner<double> QuirkyP = QuirkyIFactory.createPreconditioner(sop);

        // Playa::FGMRESSettings settings;
        // Playa::FGMRESSolver solver = Playa::FGMRESSolver(settings);
        // solver.setUserPrec(QuirkyIFactory);

        Teuchos::ParameterXMLFileReader reader("quirk_gmres.xml");
        Teuchos::ParameterList solverParams = reader.getParameters();
        Teuchos::ParameterList innerSolverParams = solverParams.sublist("Inner Solve");
        Teuchos::ParameterList outerSolverParams = solverParams.sublist("Outer Solve");
        Playa::LinearSolver<double> innerSolver = Playa::LinearSolverBuilder::createSolver(innerSolverParams);
        Playa::LinearSolver<double> outerSolver = Playa::LinearSolverBuilder::createSolver(outerSolverParams);
        outerSolver.setUserPrec(sop, innerSolver);
        LinearOperator<double> sopInv = inverse(sop, outerSolver);

        // Teuchos::ParameterList params = new PreconditionerSettingsBase();
        // Playa::FGMRESSettings(params) settings;
        // Playa::FGMRESSolver(settings, "FGMRES") gmres;

        

        


    } catch (std::exception& e){
        Sundance::handleException(e);
    }
}

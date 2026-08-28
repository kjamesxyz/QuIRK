#ifndef QUIRKY_SOLVER_HPP
#define QUIRKY_SOLVER_HPP

#include "PlayaDefs.hpp"
#include "PlayaLinearSolverBaseDecl.hpp"
#include "PlayaHandleable.hpp"
#include "PlayaPrintable.hpp"
#include "Teuchos_Describable.hpp"
#include "Teuchos_Array.hpp"
#include "Teuchos_RefCountPtr.hpp"
#include "Teuchos_ParameterList.hpp"

namespace Playa {
    using namespace Teuchos;

    class QuirkySolver: public LinearSolverBase<double>,
                        public Playa::Handleable<LinearSolverBase<double>>,
                        public Printable,
                        public Describeable
    {
        public: 
            // ctor
            QuirkySolver(const Teuchos::ParameterList& params, const string& name = "QuIRK");

            // dtor
            virtual ~QuirkySolver(){;}

            // set preconditioner
            void setPrecond(const LinearOperator<double>& P, const LinearSolver<double>& PrecSolver);

            // naming interface
            void print(std::ostream& os) const {
                os << description() << std::endl;
            }

            // description interface
            std::string description() const {
                return "A QuIRKy solver";
            }

            // Solve method
            virtual SolverState<double> solve(
                const LinearOperator<double>& op,
                const Vector<double>& rhs,
                Vector<double>& soln
            ) const;

            // RCP stuff
            virtual RCP<LinearSolverBase<double>> getRcp() {
                return rcp(this);
            }
        
        private: 
            bool usePrecond_; 

    }
}

/*
    Trampoline to create a diagonal matrix from a vector. 
*/

#include <atomic>

#include "quirk/QuirkyDiagonalOperator.hpp"

#include "Epetra_Vector.h"
#include "PlayaEpetraVector.hpp"
#include "PlayaLinearOperatorImpl.hpp"
#include "PlayaLinearOpWithSpacesDecl.hpp"
#include "PlayaVectorImpl.hpp"

namespace {

    std::atomic<long> applyCount{0}; // counter for diagonalApplyCount()

    class QuirkyDiagonalOperator : public Playa::LinearOpWithSpaces<double> {
        public:
            // Anonymous ctor
            QuirkyDiagonalOperator(const Playa::Vector<double>& diag, const Playa::VectorSpace<double>& space)
                : Playa::LinearOpWithSpaces<double>(space,space),
                diag_(diag) {}

            // Override Playa::LinearOpWithSpaces<double>'s apply method
            void apply(Teuchos::ETransp, const Playa::Vector<double>& in, Playa::Vector<double> out) const override {
                applyCount.fetch_add(1, std::memory_order_relaxed); // Add to the apply counter

                const Epetra_Vector& diag = Playa::EpetraVector::getConcrete(diag_); // Extract the values from the diagonal vector.
                const Epetra_Vector& x = Playa::EpetraVector::getConcrete(in); // Extract the values from the input vector.
                Epetra_Vector& y = Playa::EpetraVector::getConcrete(out); // Extract the values from the output vector.

                // Applying a diagonal matrix is equivalent to pointwise multiplication by diagonal entries.
                const int err = y.Multiply(1.0,diag,x,0.0); 

                // Make sure this doesn't cause problems.
                TEUCHOS_TEST_FOR_EXCEPTION(err != 0, std::runtime_error, "QuirkyDiagonalOperator.apply() failed.");
            }

        private:
            const Playa::Vector<double> diag_;
    };

} // end namespace anonymous


namespace quirk {
    
    // Public-facing ctor
    Playa::LinearOperator<double> makeDiagonalOperator(
        const Playa::Vector<double>& diag,
        const Playa::VectorSpace<double>& space
    ) {
        Teuchos::RCP<Playa::LinearOperatorBase<double>> op = Teuchos::rcp(new QuirkyDiagonalOperator(diag, space));
        return Playa::LinearOperator<double>(op);
    }

    // Public-facing counter for testing.
    long diagonalApplyCount() {
        return applyCount.load();
    }

    // Reset public-facing counter. 
    void resetDiagonalApplyCount() {
        applyCount.store(0);
    }
} // end namespace quirk

#include <atomic>

#include "quirk/QuirkyDiagonalOperator.hpp"

#include "Epetra_Vector.h"
#include "PlayaEpetraVector.hpp"
#include "PlayaLinearOperatorImpl.hpp"
#include "PlayaLinearOpWithSpacesDecl.hpp"
#include "PlayaVectorImpl.hpp"

namespace {

    std::atomic<long> applyCount{0};

    class QuirkyDiagonalOperator : public Playa::LinearOpWithSpaces<double> {
        public:
            QuirkyDiagonalOperator(const Playa::Vector<double>& diag, const Playa::VectorSpace<double>& space)
                : Playa::LinearOpWithSpaces<double>(space,space),
                diag_(diag) {}

            void apply(Teuchos::ETransp, const Playa::Vector<double>& in, Playa::Vector<double> out) const override {
                applyCount.fetch_add(1, std::memory_order_relaxed);
                const Epetra_Vector& diag = Playa::EpetraVector::getConcrete(diag_);
                const Epetra_Vector& x = Playa::EpetraVector::getConcrete(in);
                Epetra_Vector& y = Playa::EpetraVector::getConcrete(out);
                const int err = y.Multiply(1.0,diag,x,0.0); 
                TEUCHOS_TEST_FOR_EXCEPTION(err != 0, std::runtime_error, "QuirkyDiagonalOperator.apply() failed.");
            }

        private:
            const Playa::Vector<double> diag_;
    };

} // end namespace anonymous


namespace quirk {
    Playa::LinearOperator<double> makeDiagonalOperator(
        const Playa::Vector<double>& diag,
        const Playa::VectorSpace<double>& space
    ) {
        Teuchos::RCP<Playa::LinearOperatorBase<double>> op = Teuchos::rcp(new QuirkyDiagonalOperator(diag, space));
        return Playa::LinearOperator<double>(op);
    }

    long diagonalApplyCount() {
        return applyCount.load();
    }

    void resetDiagonalApplyCount() {
        applyCount.store(0);
    }
} // end namespace quirk

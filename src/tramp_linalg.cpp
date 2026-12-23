#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>

#include "quirk/tramp_linalg.hpp"
#include "Epetra_Vector.h"
#include "PlayaEpetraVector.hpp"
#include "Teuchos_RCP.hpp"

namespace py = pybind11;

static Playa::Vector<double> reciprocal(const Playa::Vector<double>& v){
    Playa::Vector<double> r = v.copy();
    Epetra_Vector& raw = Playa::EpetraVector::getConcrete(r);
    raw.Reciprocal(raw);
    return r;
    // Playa::Vector<double> r = v.copy();
    // Epetra_Vector& raw = Playa::EpetraVector::getConcrete(r);
    // raw.Reciprocal(raw);
    // return r;
}

// static Playa::Vector<double> reciprocal(const Playa::Vector<double>& v){
//     Teuchos::RCP<const Epetra_Vector>& epv = Playa::EpetraVector::getConcretePtr(v);

//     Vector<double> rtn = A.domain().createMember();
//     rtn.acceptCopyOf(epv.Reciprocal(epv);
//     return rtn;
// }
// static Playa::Vector<double> diagonal(const Playa::LinearOperator<double>& A){
//     RCP<const Epetra_CrsMatrix> epMat = PlayA::EpetraVector::getConcretePtr();
//     // RCP
//     // Playa::Vector<double> d = A.range().createMember();
//     // Epetra_Vector& raw = Playa::EpetraVector::getConcrete(d);
//     // return d;
// }

// static Playa::Vector<double> reciprocal(const Playa::Vector<double>& v){
//     auto epVec = Teuchos::rcp_dynamic_cast<const Playa::EpetraVector>(v.ptr());
//     Playa::Vector<double> r = v.space().createMember();
//     Epetra_Vector& raw = Playa::EpetraVector::getConcrete(r);
    
// }

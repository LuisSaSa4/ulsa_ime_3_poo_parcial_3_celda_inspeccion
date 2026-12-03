#include "CriterioInspeccion.h"

namespace calidad {
bool CriterioPeso::evaluar(const Pieza& pieza) const{
return pieza.peso() >= 10.0 && pieza.peso() <= 15.0;

}

std::unique_ptr<CriterioInspeccion> CriterioPeso::clonar() const {
    return std::make_unique<CriterioPeso>(*this);
}

bool CriterioLongitud::evaluar(const Pieza& pieza) const{
    return pieza.largo() >= 49.5 && pieza.largo() <=50.5;
}

std::unique_ptr<CriterioInspeccion> CriterioLongitud::clonar() const {
    return std::make_unique<CriterioLongitud>(*this);
}

}
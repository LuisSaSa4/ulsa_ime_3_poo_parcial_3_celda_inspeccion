
#include "SensorTemperatura.h"

namespace calidad
{

    // Constructor
    SensorTemperatura::SensorTemperatura(const std::string& id)
        : Dispositivo(id),
          criterio_(std::make_unique<CriterioTemperatura>())
    {
    }


    // Constructor de copia con ID nuevo
    SensorTemperatura::SensorTemperatura(
        const SensorTemperatura& otro,
        const std::string& nuevoId
    )
        : Dispositivo(otro, nuevoId),
          criterio_(otro.criterio_->clonar())
    {
    }


    
    bool SensorTemperatura::inspeccionar(const Pieza& pieza) const
    {
        return criterio_->evaluar(pieza.temperatura());
    }


 
    const std::string& SensorTemperatura::descripcion() const
    {
        static const std::string texto = "Sensor de temperatura";
        return texto;
    }


    
    std::unique_ptr<Dispositivo> SensorTemperatura::clonar(
        const std::string& nuevoId
    ) const
    {
        return std::make_unique<SensorTemperatura>(*this, nuevoId);
    }

}


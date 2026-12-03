
#pragma once

#include "Dispositivo.h"

namespace calidad {

class SensorTemperatura final : public Dispositivo {

public:
    explicit SensorTemperatura(const std::string& id);

    bool inspeccionar(const Pieza& pieza) const override;

    SensorTemperatura(
            const SensorTemperatura& otro,
            const std::string& nuevoId


    const std::string& descripcion() const override;

     bool inspeccionar(const Pieza& pieza) const override;

     const std::string& descripcion() const override;

};

}  // namespace calidad

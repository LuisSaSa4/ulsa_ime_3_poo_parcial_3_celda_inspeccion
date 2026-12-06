
#pragma once

#include <vector>
#include <memory>
#include <string>

#include "Dispositivo.h"
#include "Pieza.h"
#include "ReporteTurno.h"
#include "CatalogoPrototipos.h"

namespace calidad {

class CeldaInspeccion {
private:
    std::vector<Dispositivo*> dispositivos_;  
    ReporteTurno reporte_;                    
    CatalogoPrototipos catalogo_;             

public:
    void agregarDispositivo(Dispositivo* d);
    void iniciarTurno();
    bool procesar(const Pieza& pieza);
    const ReporteTurno& reporte() const;

    bool registrarPrototipo(
        const std::string& clave,
        std::unique_ptr<Dispositivo> prototipo
    );

    std::unique_ptr<Dispositivo> crearDispositivo(
        const std::string& clave,
        const std::string& nuevoId
    ) const;
};

}  // namespace calidad

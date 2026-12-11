#pragma once

#include "sensor.h"

#include <string>
#include <vector>

enum class EstadoECU
{
    INIT,
    OPERATIONAL,
    DEGRADED,
    SAFE_STATE
};

class Ecu {

    private:

        std::vector<Sensor> sensores;

        EstadoECU estado;

    public:

        Ecu();

        void actualizar(double velocidad, double rpm, double temperatura, double bateria, double presionAceite);

        void diagnosticar();

        EstadoECU obtenerEstado() const;

        const std::vector<Sensor>& obtenerSensores() const;

        const Sensor* buscarSensor(const std::string& nombre) const;

        int contarSensoresConFalla() const;

};




#include "ecu.h"

#include <algorithm>

Ecu::Ecu() : estado(EstadoECU::INIT)
{
    sensores.emplace_back("Velocidad", "km/h", 0.0, 220.0);

    sensores.emplace_back("RPM", "rpm", 600.0, 7000.0);

    sensores.emplace_back("Temperatura", "C", 0.0, 110);

    sensores.emplace_back("Bateria", "V", 11.5, 15.0);

    sensores.emplace_back("Presion aceite", "psi", 0.8, 6.0);
}

void Ecu::actualizar(
    double velocidad, 
    double rpm, 
    double temperatura, 
    double bateria, 
    double presionAceite
)
{
    Sensor* sensorVelocidad = nullptr;
    Sensor* sensorRPM = nullptr;
    Sensor* sensorTemperatura = nullptr;
    Sensor* sensorBateria = nullptr;
    Sensor* sensorPresion = nullptr;

    for(Sensor& sensor : sensores)
    {
        if(sensor.obtenerNombre() == "Velocidad")
        {
            sensorVelocidad = &sensor;
        }

        else if(sensor.obtenerNombre() == "RPM")
        {
            sensorRPM = &sensor;
        }

        else if(sensor.obtenerNombre() == "Temperatura")
        {
            sensorTemperatura = &sensor;
        }

        else if(sensor.obtenerNombre() == "Bateria")
        {
            sensorBateria = &sensor;
        }

        else if(sensor.obtenerNombre() == "Presion aceite")
        {
            sensorPresion = &sensor;
        }
    }

    if(sensorVelocidad != nullptr)
    {
        sensorVelocidad -> actualizar(velocidad);
    }

    if(sensorRPM != nullptr)
    {
        sensorRPM -> actualizar(rpm);
    }

    if(sensorTemperatura != nullptr)
    {
        sensorTemperatura -> actualizar(temperatura);
    }

    if(sensorBateria != nullptr)
    {
        sensorBateria -> actualizar(bateria);
    }

    if(sensorPresion != nullptr)
    {
        sensorPresion -> actualizar(presionAceite);
    }

    diagnosticar();
}

void Ecu::diagnosticar()
{
    bool fallaCritica = false;
    bool fallaNoCritica = false;

    std::for_each(
        sensores.begin(), 
        sensores.end(), 
        [&](const Sensor& sensor)
        {
            if(!sensor.esValido())
            {
                if(sensor.obtenerNombre() == "Temperatura" || sensor.obtenerNombre() == "Presion aceite")
                {
                    fallaCritica = true;
                }
                else
                {
                    fallaNoCritica = true;
                }
            }
        }
    );

    if(fallaCritica)
    {
        estado = EstadoECU::SAFE_STATE;
    }
    else if(fallaNoCritica)
    {
        estado = EstadoECU::DEGRADED;
    }
    else
    {
        estado = EstadoECU::OPERATIONAL;
    }
}


EstadoECU Ecu::obtenerEstado() const
{
    return estado;
}


const std::vector<Sensor>& Ecu::obtenerSensores() const
{
    return sensores;
}

const Sensor* Ecu::buscarSensor(const std::string& nombre) const
{
    auto encontrado = std::find_if(
        sensores.begin(), 
        sensores.end(), 
        [&](const Sensor& sensor)
        {
            return sensor.obtenerNombre() == nombre;
        }
    );

    if(encontrado != sensores.end())
    {
        return &(*encontrado);
    }

    return nullptr;
}


int Ecu::contarSensoresConFalla() const
{
    return static_cast<int>(
        std::count_if(
            sensores.begin(),
            sensores.end(),
            [](const Sensor& sensor)
            {
                return !sensor.esValido();
            }
        )
    );
}
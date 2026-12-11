#include "sensor.h"
#include "VehicleSimulator.h"
#include "ecu.h"
#include "dashboard.h"

#include <chrono>
#include <thread>


int main(){

    const unsigned int SEMILLA = 12345;

    VehicleSimulator simulator(SEMILLA);

    Ecu ecu;

    Dashboard dashboard;

    while(true)
    {
        simulator.actualizar();

        ecu.actualizar(simulator.obtenerVelocidad(), 
                       simulator.obtenerRPM(), 
                       simulator.obtenerTemperatura(), 
                       simulator.obtenerVoltaje(), 
                       simulator.obtenerPresionAceite());

        dashboard.mostrar(ecu);

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        
    }

    return 0;
}
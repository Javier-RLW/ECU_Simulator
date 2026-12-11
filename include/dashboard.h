#pragma once

#include "ecu.h"


class Dashboard
{
    private:

        const std::string estadoAtexto(EstadoECU estado) const;

        void mostrarBarra(double valor, double minimo, double maximo, int ancho) const;

    public:

        void mostrar(const Ecu& ecu) const;

};
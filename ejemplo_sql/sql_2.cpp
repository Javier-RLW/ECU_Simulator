#include <sqlite3.h>
#include <iostream>
#include <string>

int main()
{
    sqlite3* db = nullptr;

    if(sqlite3_open("alumnos.db", &db) != SQLITE_OK)
    {
        std::cerr << (db ? sqlite3_errmsg(db) : "No se pudo abrir la base") << "\n";
        sqlite3_close(db);
        return 1;
    }

    const char* sql = R"sql(CREATE TABLE IF NOT EXISTS alumnos (
                            id INTEGER PRIMARY KEY, 
                            nombre TEXT NOT NULL, 
                            calificacion REAL NOT NULL);
                            )sql";

    if(sqlite3_exec(db, sql, nullptr, nullptr, nullptr) != SQLITE_OK)
    {
        std::cerr << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        return 1;
    }

    const std::string nombre = "Javier";

    const double calificacion = 9.5;

    const char* insertar = "INSERT OR IGNORE INTO alumnos(nombre, calificacion) VALUES (?1, ?2);";

    sqlite3_stmt* sentencia = nullptr;

    int resultado = sqlite3_prepare_v2(db, insertar, -1, &sentencia, nullptr);

    if(resultado == SQLITE_OK)
    {
        resultado = sqlite3_bind_text(sentencia, 1, nombre.c_str(), -1, SQLITE_TRANSIENT);
    }

    if(resultado == SQLITE_OK)
    {
        resultado = sqlite3_bind_double(sentencia, 2, calificacion);
    }

    if(resultado == SQLITE_OK)
    {
        resultado = sqlite3_step(sentencia);
    }

    const bool guardado = resultado == SQLITE_DONE;

    if(guardado)
    {
        std::cout << nombre << " Guardado con ID: " << sqlite3_last_insert_rowid(db) << "\n";
    }
    else
    {
        std::cerr << sqlite3_errmsg(db) << "\n";
    }

    sqlite3_finalize(sentencia);

    sqlite3_close(db);

    
    return 0;
}
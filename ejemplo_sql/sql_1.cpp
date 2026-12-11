#include <sqlite3.h>
#include <iostream>

int main(){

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
                            
                            INSERT OR IGNORE INTO alumnos(id, nombre, calificacion)
                            VALUES (1, 'Ana', 9.2), (2, 'Luis', 6.5);
                            )sql";

    if(sqlite3_exec(db, sql, nullptr, nullptr, nullptr) != SQLITE_OK)
    {
        std::cerr << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        return 1;
    }

    sqlite3_close(db);

    std::cout << "Datos guardados con normalidad\n";

    return 0;
}

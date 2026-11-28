// Todas las clases que necesitaremos
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Usuario {
    private:
        int id; string nombre; string carrera; int registro;
    public:
        Usuario(int id, const string nombre, const string carrera, const int registro) : id(id), nombre(nombre), carrera(carrera), registro(registro) {}
        int getID() const { return id; }
        string getNombre() const { return nombre; }
        string getCarrera() const { return carrera; }
        int getRegistro() const { return registro; }
        
        void mostrar() {
            cout << "Nombre:   " << nombre << "." << endl;
            cout << "Registro: " << registro << "." << endl;
            cout << "Carrera:  " << carrera << "." << endl;
        }
};

class Mensaje {
    private:
        int id;
        string emisor;
        string destino;
        string contenidoOriginal;
        string contenidoVisible;
        bool esGrupal;
        bool infringeNormas;
    public:
        Mensaje(int id, const string emisor, const string destino, const string original, const string visible, bool esGrupal, bool infringeNormas) : 
        id(id), emisor(emisor), destino(destino), contenidoOriginal(original), contenidoVisible(visible), esGrupal(esGrupal), infringeNormas(infringeNormas) {}
        int getID() const { return id; }
        string getEmisor() const { return emisor; }
        string getDestino() const { return destino; }
        string getContenidoVisible() const { return contenidoVisible; }
        bool getEsGrupal() const { return esGrupal; }
        bool tieneInfraccion() const { return infringeNormas; }
        
        void mostrar() const {
            string tipo = esGrupal ? "[GRUPO: " + destino + "]" : "[PRIVADO -> " + destino + "]";
            string alerta = infringeNormas ? "[MODERADO]" : "";
            cout << "#" << id << " " << tipo << alerta << "\n";
            cout << "" << emisor << ": " << contenidoVisible << "\n";
        }
};

class Grupo {
    private:
        int id;
        string nombre;
        vector<string> miembros;
        vector<Mensaje> mensajes;
    
    public:
        Grupo(int id, const string nombre) : id(id), nombre(nombre) {}
    
        int getId() const { return id; }
        string getNombre() const { return nombre; }
        const vector<Mensaje>& getMensajes() const { return mensajes; }
    
        bool esMiembro(const string& nombreUsuario) const {
            string objetivo = aMinusculas(nombreUsuario);
            for (size_t i = 0; i < miembros.size(); i++) {
                if (aMinusculas(miembros[i]) == objetivo) {
                    return true;
                }
            }
            return false;
        }
    
        bool agregarMiembro(const string& nombreUsuario) {
            if (esMiembro(nombreUsuario)) {
                return false;
            }
            miembros.push_back(nombreUsuario);
            return true;
        }
    
        void agregarMensaje(const Mensaje& msg) {
            mensajes.push_back(msg);
        }
    
        void mostrarInfo() const {
            cout << "  ID: " << setw(3) << id
                 << " | Grupo: " << setw(18) << left << nombre << right
                 << " | Miembros (" << miembros.size() << "): ";
            if (miembros.empty()) {
                cout << "Sin miembros";
            } else {
                for (size_t i = 0; i < miembros.size(); i++) {
                    cout << miembros[i] << (i + 1 < miembros.size() ? ", " : "");
                }
            }
            cout << "\n";
        }
    
        void mostrarHistorial() const {
            cout << "\n--- Historial del grupo: " << nombre << " ---\n";
            if (mensajes.empty()) {
                cout << "  No hay mensajes en este grupo todavia.\n";
                return;
            }
            for (size_t i = 0; i < mensajes.size(); i++) {
                mensajes[i].mostrar();
            }
        }
};

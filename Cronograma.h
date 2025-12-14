
#ifndef CRONOGRAMA_H 
#define CRONOGRAMA_H

#include <string>
#include <vector>
#include <map>

// ---------------------------
// Rango semanal del cronograma
// ---------------------------
struct Periodo {
    int semanaInicio;
    int semanaFin;

    Periodo() : semanaInicio(1), semanaFin(1) {}
    Periodo(int si, int sf) : semanaInicio(si), semanaFin(sf) {}

    bool esValido() const {
        if (semanaInicio < 1 || semanaFin < 1) return false;
        if (semanaInicio > semanaFin) return false;
        // Limitar a 1..52 por seguridad (el manual sugiere 1..11)
        if (semanaInicio > 52 || semanaFin > 52) return false;
        return true;
    }

    std::string str() const;
};

enum Fase {
    GRUPO_TRABAJO = 0,
    DIAGNOSTICO   = 1,
    PLAN_ACCION   = 2,
    CALENDARIO    = 3,
    EJECUCION     = 4,
    EVALUACION    = 5,
    COMUNICACION  = 6
};

enum Agente {
    DOCENTE = 0,
    LIMPIEZA_CONSERJERIA = 1,
    PATRULLA_VERDE = 2,
    EQUIPO_DIRECTIVO = 3
};

enum EstadoTarea {
    PENDIENTE = 0,
    EN_CURSO  = 1,
    COMPLETADA = 2
};


std::string faseToString(Fase f);
std::string agenteToString(Agente a);
std::string estadoToString(EstadoTarea e);


class Tarea {
private:
    int id;
    std::string nombre;
    Fase fase;
    Agente agente;
    Periodo periodo;
    EstadoTarea estado;

    std::vector<std::string> categorias; // etiquetas
    std::map<std::string, std::string> caracteristicas; // atributos flexibles
    std::vector<int> dependencias; // ids de tareas de las que depende

public:
    Tarea(int id_,
          const std::string& nombre_,
          Fase fase_,
          Agente agente_,
          const Periodo& periodo_,
          EstadoTarea estado_ = PENDIENTE);


    int getId() const;
    std::string getNombre() const;
    Fase getFase() const;
    Agente getAgente() const;
    Periodo getPeriodo() const;
    EstadoTarea getEstado() const;
    const std::vector<std::string>& getCategorias() const;
    const std::map<std::string, std::string>& getCaracteristicas() const;
    const std::vector<int>& getDependencias() const;

    
    void setNombre(const std::string& n);
    void setFase(Fase f);
    void setAgente(Agente a);
    void setPeriodo(const Periodo& p);
    void setEstado(EstadoTarea e);

    
    void addCategoria(const std::string& cat);
    bool eliminarCategoria(const std::string& cat);
    void setCaracteristica(const std::string& clave, const std::string& valor);
    bool eliminarCaracteristica(const std::string& clave);
    bool tieneCaracteristica(const std::string& clave) const;
    std::string getCaracteristica(const std::string& clave) const;

   
    void addDependencia(int idTarea);
    bool eliminarDependencia(int idTarea);
    bool dependeDe(int idTarea) const;

  
    std::string resumen() const;
};


class Cronograma {
private:
    std::vector<Tarea> tareas;
    int siguienteId;

public:
    Cronograma();

   
    int crearTarea(const std::string& nombre,
                   Fase fase,
                   Agente agente,
                   const Periodo& periodo,
                   EstadoTarea estado = PENDIENTE);

    bool editarTarea(int id,
                     const std::string& nombre,
                     Fase fase,
                     Agente agente,
                     const Periodo& periodo,
                     EstadoTarea estado);

    bool eliminarTarea(int id);

    const Tarea* obtenerTarea(int id) const;
    Tarea* obtenerTareaMutable(int id);

    const std::vector<Tarea>& listar() const;

    // Consultas / Agrupación
    std::vector<Tarea> filtrarPorFase(Fase fase) const;
    std::vector<Tarea> filtrarPorAgente(Agente agente) const;
    std::vector<Tarea> buscarPorCaracteristica(const std::string& clave,
                                               const std::string& valor) const;

    // Carga de ejemplo basada en el manual Naturaliza/Ecoembes
    void cargarEjemplo();
};


void ejecutarMenu();

#endif 



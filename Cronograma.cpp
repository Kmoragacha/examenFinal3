
#include "cronograma.h"
#include <iostream>
#include <sstream>
#include <limits>


std::string Periodo::str() const {
    std::ostringstream os;
    os << "Semanas " << semanaInicio << "-" << semanaFin;
    return os.str();
}


std::string faseToString(Fase f) {
    switch (f) {
        case GRUPO_TRABAJO: return "Grupo de trabajo";
        case DIAGNOSTICO:   return "Diagnostico";
        case PLAN_ACCION:   return "Plan de accion";
        case CALENDARIO:    return "Calendario";
        case EJECUCION:     return "Ejecucion";
        case EVALUACION:    return "Evaluacion";
        case COMUNICACION:  return "Comunicacion";
        default:            return "Desconocida";
    }
}

std::string agenteToString(Agente a) {
    switch (a) {
        case DOCENTE:              return "Docente";
        case LIMPIEZA_CONSERJERIA: return "Limpieza/Conserjeria";
        case PATRULLA_VERDE:       return "Patrulla Verde";
        case EQUIPO_DIRECTIVO:     return "Equipo Directivo";
        default:                   return "Desconocido";
    }
}

std::string estadoToString(EstadoTarea e) {
    switch (e) {
        case PENDIENTE:  return "Pendiente";
        case EN_CURSO:   return "En curso";
        case COMPLETADA: return "Completada";
        default:         return "Desconocido";
    }
}


Tarea::Tarea(int id_,
             const std::string& nombre_,
             Fase fase_,
             Agente agente_,
             const Periodo& periodo_,
             EstadoTarea estado_)
    : id(id_), nombre(nombre_), fase(fase_), agente(agente_),
      periodo(periodo_), estado(estado_) {}

int Tarea::getId() const { return id; }
std::string Tarea::getNombre() const { return nombre; }
Fase Tarea::getFase() const { return fase; }
Agente Tarea::getAgente() const { return agente; }
Periodo Tarea::getPeriodo() const { return periodo; }
EstadoTarea Tarea::getEstado() const { return estado; }
const std::vector<std::string>& Tarea::getCategorias() const { return categorias; }
const std::map<std::string, std::string>& Tarea::getCaracteristicas() const { return caracteristicas; }
const std::vector<int>& Tarea::getDependencias() const { return dependencias; }

void Tarea::setNombre(const std::string& n) { nombre = n; }
void Tarea::setFase(Fase f) { fase = f; }
void Tarea::setAgente(Agente a) { agente = a; }
void Tarea::setPeriodo(const Periodo& p) { periodo = p; }
void Tarea::setEstado(EstadoTarea e) { estado = e; }

void Tarea::addCategoria(const std::string& cat) { categorias.push_back(cat); }

bool Tarea::eliminarCategoria(const std::string& cat) {
    for (std::size_t i = 0; i < categorias.size(); ++i) {
        if (categorias[i] == cat) {
            categorias.erase(categorias.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

void Tarea::setCaracteristica(const std::string& clave, const std::string& valor) {
    caracteristicas[clave] = valor;
}

bool Tarea::eliminarCaracteristica(const std::string& clave) {
    std::map<std::string,std::string>::iterator it = caracteristicas.find(clave);
    if (it != caracteristicas.end()) {
        caracteristicas.erase(it);
        return true;
    }
    return false;
}

bool Tarea::tieneCaracteristica(const std::string& clave) const {
    return caracteristicas.find(clave) != caracteristicas.end();
}

std::string Tarea::getCaracteristica(const std::string& clave) const {
    std::map<std::string, std::string>::const_iterator it = caracteristicas.find(clave);
    if (it != caracteristicas.end()) return it->second;
    return "";
}

void Tarea::addDependencia(int idTarea) { dependencias.push_back(idTarea); }

bool Tarea::eliminarDependencia(int idTarea) {
    for (std::size_t i = 0; i < dependencias.size(); ++i) {
        if (dependencias[i] == idTarea) {
            dependencias.erase(dependencias.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

bool Tarea::dependeDe(int idTarea) const {
    for (std::size_t i = 0; i < dependencias.size(); ++i) {
        if (dependencias[i] == idTarea) return true;
    }
    return false;
}

std::string Tarea::resumen() const {
    std::ostringstream os;
    os << "ID " << id << " | " << nombre << "\n";
    os << "  Fase: " << faseToString(fase)
       << " | Agente: " << agenteToString(agente)
       << " | Estado: " << estadoToString(estado) << "\n";
    os << "  Periodo: " << periodo.str() << "\n";
    if (!categorias.empty()) {
        os << "  Categorias: ";
        for (std::size_t i = 0; i < categorias.size(); ++i) {
            os << (i ? ", " : "") << categorias[i];
        }
        os << "\n";
    }
    if (!caracteristicas.empty()) {
        os << "  Caracteristicas:\n";
        for (std::map<std::string,std::string>::const_iterator it = caracteristicas.begin();
             it != caracteristicas.end(); ++it) {
            os << "    - " << it->first << ": " << it->second << "\n";
        }
    }
    if (!dependencias.empty()) {
        os << "  Depende de tareas: ";
        for (std::size_t i = 0; i < dependencias.size(); ++i) {
            os << (i ? ", " : "") << dependencias[i];
        }
        os << "\n";
    }
    return os.str();
}


Cronograma::Cronograma() : siguienteId(1) {}

int Cronograma::crearTarea(const std::string& nombre,
                           Fase fase,
                           Agente agente,
                           const Periodo& periodo,
                           EstadoTarea estado) {
    if (!periodo.esValido()) return -1; // error de validación
    int idAsignado = siguienteId++;
    tareas.push_back(Tarea(idAsignado, nombre, fase, agente, periodo, estado));
    return idAsignado;
}

bool Cronograma::editarTarea(int id,
                             const std::string& nombre,
                             Fase fase,
                             Agente agente,
                             const Periodo& periodo,
                             EstadoTarea estado) {
    if (!periodo.esValido()) return false;
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].getId() == id) {
            tareas[i].setNombre(nombre);
            tareas[i].setFase(fase);
            tareas[i].setAgente(agente);
            tareas[i].setPeriodo(periodo);
            tareas[i].setEstado(estado);
            return true;
        }
    }
    return false;
}

bool Cronograma::eliminarTarea(int id) {
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].getId() == id) {
            tareas.erase(tareas.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

const Tarea* Cronograma::obtenerTarea(int id) const {
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].getId() == id) return &tareas[i];
    }
    return NULL;
}

Tarea* Cronograma::obtenerTareaMutable(int id) {
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].getId() == id) return &tareas[i];
    }
    return NULL;
}

const std::vector<Tarea>& Cronograma::listar() const { return tareas; }

std::vector<Tarea> Cronograma::filtrarPorFase(Fase fase) const {
    std::vector<Tarea> out;
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].getFase() == fase) out.push_back(tareas[i]);
    }
    return out;
}

std::vector<Tarea> Cronograma::filtrarPorAgente(Agente agente) const {
    std::vector<Tarea> out;
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].getAgente() == agente) out.push_back(tareas[i]);
    }
    return out;
}

std::vector<Tarea> Cronograma::buscarPorCaracteristica(const std::string& clave,
                                                       const std::string& valor) const {
    std::vector<Tarea> out;
    for (std::size_t i = 0; i < tareas.size(); ++i) {
        if (tareas[i].tieneCaracteristica(clave)) {
            std::string v = tareas[i].getCaracteristica(clave);
            if (v == valor) out.push_back(tareas[i]);
        }
    }
    return out;
}



static void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int leerEntero(const std::string& etiqueta) {
    int valor;
    while (true) {
        std::cout << etiqueta;
        if (std::cin >> valor) {
            limpiarEntrada();
            return valor;
        } else {
            std::cout << "Entrada no valida. Intente de nuevo.\n";
            limpiarEntrada();
        }
    }
}

static std::string leerLinea(const std::string& etiqueta) {
    std::string s;
    std::cout << etiqueta;
    std::getline(std::cin, s);
    return s;
}

static Fase leerFase() {
    std::cout << "Seleccione fase:\n"
              << " 0) Grupo de trabajo\n"
              << " 1) Diagnostico\n"
              << " 2) Plan de accion\n"
              << " 3) Calendario\n"
              << " 4) Ejecucion\n"
              << " 5) Evaluacion\n"
              << " 6) Comunicacion\n";
    int f = leerEntero("Fase (0-6): ");
    if (f < 0) f = 0;
    if (f > 6) f = 6;
    return static_cast<Fase>(f);
}

static Agente leerAgente() {
    std::cout << "Seleccione agente:\n"
              << " 0) Docente\n"
              << " 1) Limpieza/Conserjeria\n"
              << " 2) Patrulla Verde\n"
              << " 3) Equipo Directivo\n";
    int a = leerEntero("Agente (0-3): ");
    if (a < 0) a = 0;
    if (a > 3) a = 3;
    return static_cast<Agente>(a);
}

static EstadoTarea leerEstado() {
    std::cout << "Seleccione estado:\n"
              << " 0) Pendiente\n"
              << " 1) En curso\n"
              << " 2) Completada\n";
    int e = leerEntero("Estado (0-2): ");
    if (e < 0) e = 0;
    if (e > 2) e = 2;
    return static_cast<EstadoTarea>(e);
}

static Periodo leerPeriodo() {
    int si = leerEntero("Semana inicio (>=1): ");
    int sf = leerEntero("Semana fin (>=inicio): ");
    return Periodo(si, sf);
}

static void mostrarTareas(const std::vector<Tarea>& ts) {
    if (ts.empty()) {
        std::cout << "No hay tareas.\n";
        return;
    }
    std::cout << "----------------- TAREAS -----------------\n";
    for (std::size_t i = 0; i < ts.size(); ++i) {
        std::cout << ts[i].resumen();
        std::cout << "------------------------------------------\n";
    }
}


static void editarCampoPeriodo(Tarea* t) {
    if (!t) return;
    Periodo p = t->getPeriodo();
    std::cout << "Periodo actual: " << p.str() << "\n";
    std::cout << "Editar periodo:\n";
    std::cout << " 1) Cambiar semana inicio\n";
    std::cout << " 2) Cambiar semana fin\n";
    std::cout << " 3) Cambiar ambas (inicio/fin)\n";
    int op = leerEntero("Opcion (1-3): ");
    if (op == 1) {
        int si = leerEntero("Nueva semana inicio: ");
        Periodo nuevo(si, p.semanaFin);
        if (nuevo.esValido()) { t->setPeriodo(nuevo); std::cout << "Periodo actualizado.\n"; }
        else std::cout << "Error: periodo no valido.\n";
    } else if (op == 2) {
        int sf = leerEntero("Nueva semana fin: ");
        Periodo nuevo(p.semanaInicio, sf);
        if (nuevo.esValido()) { t->setPeriodo(nuevo); std::cout << "Periodo actualizado.\n"; }
        else std::cout << "Error: periodo no valido.\n";
    } else if (op == 3) {
        Periodo nuevo = leerPeriodo();
        if (nuevo.esValido()) { t->setPeriodo(nuevo); std::cout << "Periodo actualizado.\n"; }
        else std::cout << "Error: periodo no valido.\n";
    } else {
        std::cout << "Opcion no reconocida.\n";
    }
}

static void editarCategorias(Tarea* t) {
    if (!t) return;
    std::cout << "Categorias actuales:\n";
    const std::vector<std::string>& cats = t->getCategorias();
    if (cats.empty()) std::cout << "  (sin categorias)\n";
    else {
        for (std::size_t i = 0; i < cats.size(); ++i) {
            std::cout << "  - " << cats[i] << "\n";
        }
    }
    std::cout << "Categorias - opciones:\n";
    std::cout << " 1) Agregar categoria\n";
    std::cout << " 2) Eliminar categoria (por nombre)\n";
    int op = leerEntero("Opcion (1-2): ");
    if (op == 1) {
        std::string c = leerLinea("Nombre categoria: ");
        if (!c.empty()) { t->addCategoria(c); std::cout << "Categoria agregada.\n"; }
    } else if (op == 2) {
        std::string c = leerLinea("Nombre categoria a eliminar: ");
        bool ok = t->eliminarCategoria(c);
        std::cout << (ok ? "Categoria eliminada.\n" : "No se encontro la categoria.\n");
    } else {
        std::cout << "Opcion no reconocida.\n";
    }
}

static void editarCaracteristicas(Tarea* t) {
    if (!t) return;
    std::cout << "Caracteristicas actuales:\n";
    const std::map<std::string,std::string>& ch = t->getCaracteristicas();
    if (ch.empty()) std::cout << "  (sin caracteristicas)\n";
    else {
        for (std::map<std::string,std::string>::const_iterator it = ch.begin();
             it != ch.end(); ++it) {
            std::cout << "  - " << it->first << ": " << it->second << "\n";
        }
    }
    std::cout << "Caracteristicas - opciones:\n";
    std::cout << " 1) Agregar/Modificar (clave, valor)\n";
    std::cout << " 2) Eliminar (por clave)\n";
    int op = leerEntero("Opcion (1-2): ");
    if (op == 1) {
        std::string clave = leerLinea("Clave: ");
        std::string valor = leerLinea("Valor: ");
        if (!clave.empty()) { t->setCaracteristica(clave, valor); std::cout << "Caracteristica aplicada.\n"; }
    } else if (op == 2) {
        std::string clave = leerLinea("Clave a eliminar: ");
        bool ok = t->eliminarCaracteristica(clave);
        std::cout << (ok ? "Caracteristica eliminada.\n" : "No existe esa clave.\n");
    } else {
        std::cout << "Opcion no reconocida.\n";
    }
}

static void editarDependencias(Cronograma& cron, Tarea* t) {
    if (!t) return;
    std::cout << "Dependencias actuales:\n";
    const std::vector<int>& deps = t->getDependencias();
    if (deps.empty()) std::cout << "  (sin dependencias)\n";
    else {
        for (std::size_t i = 0; i < deps.size(); ++i) {
            std::cout << "  - ID " << deps[i] << "\n";
        }
    }
    std::cout << "Dependencias - opciones:\n";
    std::cout << " 1) Agregar dependencia (ID tarea existente)\n";
    std::cout << " 2) Eliminar dependencia (ID)\n";
    int op = leerEntero("Opcion (1-2): ");
    if (op == 1) {
        int idDep = leerEntero("ID de la tarea de la que depende: ");
        const Tarea* existe = cron.obtenerTarea(idDep);
        if (!existe) {
            std::cout << "No existe tarea con ese ID.\n";
        } else if (idDep == t->getId()) {
            std::cout << "Una tarea no puede depender de si misma.\n";
        } else if (t->dependeDe(idDep)) {
            std::cout << "La dependencia ya existe.\n";
        } else {
            t->addDependencia(idDep);
            std::cout << "Dependencia agregada.\n";
        }
    } else if (op == 2) {
        int idDep = leerEntero("ID de la dependencia a eliminar: ");
        bool ok = t->eliminarDependencia(idDep);
        std::cout << (ok ? "Dependencia eliminada.\n" : "No se encontro esa dependencia.\n");
    } else {
        std::cout << "Opcion no reconocida.\n";
    }
}

static void editarCamposTarea(Cronograma& cron, int id) {
    Tarea* t = cron.obtenerTareaMutable(id);
    if (!t) {
        std::cout << "No existe una tarea con ese ID.\n";
        return;
    }

    while (true) {
        std::cout << "\n--- Edicion de tarea ID " << t->getId() << " ---\n";
        std::cout << t->resumen();
        std::cout << "Seleccione campo a editar:\n";
        std::cout << " 1) Nombre\n";
        std::cout << " 2) Fase\n";
        std::cout << " 3) Agente\n";
        std::cout << " 4) Estado\n";
        std::cout << " 5) Periodo (inicio/fin)\n";
        std::cout << " 6) Categorias (agregar/eliminar)\n";
        std::cout << " 7) Caracteristicas (agregar/modificar/eliminar)\n";
        std::cout << " 8) Dependencias (agregar/eliminar)\n";
        std::cout << " 0) Volver\n";
        int op = leerEntero("Opcion: ");

        if (op == 0) break;

        switch (op) {
            case 1: {
                std::string nombre = leerLinea("Nuevo nombre: ");
                if (!nombre.empty()) { t->setNombre(nombre); std::cout << "Nombre actualizado.\n"; }
                else std::cout << "Nombre vacio, no se aplicaron cambios.\n";
                break;
            }
            case 2: {
                Fase f = leerFase();
                t->setFase(f);
                std::cout << "Fase actualizada.\n";
                break;
            }
            case 3: {
                Agente a = leerAgente();
                t->setAgente(a);
                std::cout << "Agente actualizado.\n";
                break;
            }
            case 4: {
                EstadoTarea e = leerEstado();
                t->setEstado(e);
                std::cout << "Estado actualizado.\n";
                break;
            }
            case 5: {
                editarCampoPeriodo(t);
                break;
            }
            case 6: {
                editarCategorias(t);
                break;
            }
            case 7: {
                editarCaracteristicas(t);
                break;
            }
            case 8: {
                editarDependencias(cron, t);
                break;
            }
            default:
                std::cout << "Opcion no reconocida.\n";
                break;
        }
    }
}


void ejecutarMenu() {
    Cronograma cron;

    while (true) {
        std::cout << "\n=== MENU CRONOGRAMA ===\n";
        std::cout << "1) Crear tarea\n";
        std::cout << "2) Listar todas las tareas\n";
        std::cout << "3) Editar tarea (seleccion de campos)\n";
        std::cout << "4) Eliminar tarea\n";
        std::cout << "5) Filtrar por fase\n";
        std::cout << "6) Filtrar por agente\n";
        std::cout << "7) Buscar por caracteristica (clave/valor)\n";
        std::cout << "8) Agrupar por fase (mostrar)\n";
        std::cout << "0) Salir\n";
        int op = leerEntero("Opcion: ");

        if (op == 0) {
            std::cout << "Saliendo...\n";
            break;
        }

        switch (op) {
            case 1: {
                std::string nombre = leerLinea("Nombre: ");
                Fase fase = leerFase();
                Agente agente = leerAgente();
                Periodo p = leerPeriodo();
                EstadoTarea est = leerEstado();

                int id = cron.crearTarea(nombre, fase, agente, p, est);
                if (id >= 1) {
                    std::cout << "Tarea creada con ID " << id << "\n";
                    // Caracterizacion opcional
                    std::string clave = leerLinea("Caracteristica clave (enter para omitir): ");
                    if (!clave.empty()) {
                        std::string valor = leerLinea("Caracteristica valor: ");
                        Tarea* t = cron.obtenerTareaMutable(id);
                        if (t) t->setCaracteristica(clave, valor);
                    }
                    std::string cat = leerLinea("Categoria/etiqueta (enter para omitir): ");
                    if (!cat.empty()) {
                        Tarea* t = cron.obtenerTareaMutable(id);
                        if (t) t->addCategoria(cat);
                    }
                } else {
                    std::cout << "Error: periodo no valido.\n";
                }
                break;
            }
            case 2: {
                mostrarTareas(cron.listar());
                break;
            }
            case 3: {
                int id = leerEntero("ID de la tarea: ");
                editarCamposTarea(cron, id);
                break;
            }
            case 4: {
                int id = leerEntero("ID de la tarea a eliminar: ");
                bool ok = cron.eliminarTarea(id);
                std::cout << (ok ? "Tarea eliminada.\n" : "No se encontro esa tarea.\n");
                break;
            }
            case 5: {
                Fase f = leerFase();
                std::vector<Tarea> ts = cron.filtrarPorFase(f);
                mostrarTareas(ts);
                break;
            }
            case 6: {
                Agente a = leerAgente();
                std::vector<Tarea> ts = cron.filtrarPorAgente(a);
                mostrarTareas(ts);
                break;
            }
            case 7: {
                std::string clave = leerLinea("Clave: ");
                std::string valor = leerLinea("Valor: ");
                std::vector<Tarea> ts = cron.buscarPorCaracteristica(clave, valor);
                mostrarTareas(ts);
                break;
            }
            case 8: {
                for (int f = 0; f <= 6; ++f) {
                    Fase fase = static_cast<Fase>(f);
                    std::vector<Tarea> ts = cron.filtrarPorFase(fase);
                    if (!ts.empty()) {
                        std::cout << "\n== " << faseToString(fase) << " ==\n";
                        mostrarTareas(ts);
                    }
                }
                break;
            }
            
            default:
                               std::cout << "Opcion no reconocida.\n";
                break;
        }
    }
}    

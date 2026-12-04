
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <map>
#include <cctype>
#ifndef PUZZLE_TEST
#define NOMINMAX
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include <cmath>
#endif

using namespace std;

class Tablero
{
private:

    int fichas[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 0}
    };

public:

    // Mostrar las fichas del tablero.
    void mostrar()
    {
        for (int fila = 0; fila < 3; fila++)
        {
            for (int columna = 0; columna < 3; columna++)
            {
                if (fichas[fila][columna] == 0)
                    cout << "_ ";
                else
                    cout << fichas[fila][columna] << " ";
            }

            cout << endl;
        }
    }

    // Realizar un movimiento si es valido.
    bool mover(int numero)
    {
        int filaFicha = -1;
        int columnaFicha = -1;
        int filaVacia = -1;
        int columnaVacia = -1;

        if (numero < 1 || numero > 8)
            return false;

        for (int fila = 0; fila < 3; fila++)
        {
            for (int columna = 0; columna < 3; columna++)
            {
                if (fichas[fila][columna] == numero)
                {
                    filaFicha = fila;
                    columnaFicha = columna;
                }

                if (fichas[fila][columna] == 0)
                {
                    filaVacia = fila;
                    columnaVacia = columna;
                }
            }
        }

        int distancia = abs(filaFicha - filaVacia)
                      + abs(columnaFicha - columnaVacia);

        if (distancia == 1)
        {
            fichas[filaVacia][columnaVacia] = numero;
            fichas[filaFicha][columnaFicha] = 0;

            return true;
        }

        return false;
    }

    // NUEVO: Restaurar el tablero ordenado.
    void reiniciar()
    {
        int numero = 1;

        for (int fila = 0; fila < 3; fila++)
        {
            for (int columna = 0; columna < 3; columna++)
            {
                fichas[fila][columna] = numero;
                numero++;
            }
        }

        fichas[2][2] = 0;
    }

    // NUEVO: Comprobar si el jugador gano.
    bool ganado() const
    {
        int meta[3][3] = {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 0}
        };

        for (int fila = 0; fila < 3; fila++)
        {
            for (int columna = 0; columna < 3; columna++)
            {
                if (fichas[fila][columna] !=
                    meta[fila][columna])
                {
                    return false;
                }
            }
        }

        return true;
    }

    // NUEVO: Generar una partida con solucion.
    void mezclar(int cantidad)
    {
        reiniciar();

        int movimientos = 0;
        int anterior = 0;

        while (movimientos < cantidad)
        {
            int numero = rand() % 8 + 1;

            if (numero != anterior && mover(numero))
            {
                movimientos++;
                anterior = numero;
            }
        }

        // Evitar comenzar con el tablero resuelto.
        if (ganado())
            mover(8);
    }

// Calcular la distancia Manhattan respecto a una meta.
int manhattan(const Tablero& meta) const
{
    int distancia = 0;

    int filasMeta[9];
    int columnasMeta[9];

    // Guardar las posiciones correctas de cada ficha.
    for (int fila = 0; fila < 3; fila++)
    {
        for (int columna = 0; columna < 3; columna++)
        {
            int numero = meta.fichas[fila][columna];

            filasMeta[numero] = fila;
            columnasMeta[numero] = columna;
        }
    }

    // Calcular la distancia de cada ficha.
    for (int fila = 0; fila < 3; fila++)
    {
        for (int columna = 0; columna < 3; columna++)
        {
            int numero = fichas[fila][columna];

            if (numero != 0)
            {
                distancia +=
                    abs(fila - filasMeta[numero]) +
                    abs(columna - columnasMeta[numero]);
            }
        }
    }

    return distancia;
}

// Convertir el tablero en una clave unica.
string clave() const
{
    string resultado = "";

    for (int fila = 0; fila < 3; fila++)
    {
        for (int columna = 0; columna < 3; columna++)
        {
            resultado += char('0' + fichas[fila][columna]);
        }
    }

    return resultado;
}

// Configurar las fichas a partir de una cadena.
bool configurar(const string& datos)
{
    if (datos.size() != 9)
        return false;

    bool usados[9] = {};

    // Validar que no existan fichas repetidas.
    for (char c : datos)
    {
        if (c < '0' || c > '8')
            return false;

        int numero = c - '0';

        if (usados[numero])
            return false;

        usados[numero] = true;
    }

    // Guardar los datos en la matriz.
    for (int i = 0; i < 9; i++)
    {
        fichas[i / 3][i % 3] = datos[i] - '0';
    }

    return true;
}

// Contar las inversiones del tablero.
int inversiones() const
{
    string datos = clave();
    int total = 0;

    for (int i = 0; i < 9; i++)
    {
        for (int j = i + 1; j < 9; j++)
        {
            if (datos[i] != '0' &&
                datos[j] != '0' &&
                datos[i] > datos[j])
            {
                total++;
            }
        }
    }

    return total;
}

// Verificar si es posible alcanzar una meta.
bool tieneSolucion(const Tablero& meta) const
{
    return inversiones() % 2 ==
           meta.inversiones() % 2;
}


};

class AlgoritmoAStar
{
private:

    // Representa un estado dentro de la busqueda.
    struct Nodo
    {
        Tablero tablero;
        int g;
        int h;
        vector<int> ruta;
    };

    // Ordenar los nodos segun su costo f = g + h.
    struct CompararNodos
    {
        bool operator()(const Nodo& a,
                        const Nodo& b) const
        {
            if (a.g + a.h == b.g + b.h)
                return a.h > b.h;

            return a.g + a.h > b.g + b.h;
        }
    };

public:

    // Encontrar la secuencia de movimientos
    // desde el tablero inicial hasta la meta.
    bool resolver(const Tablero& inicio,
                  const Tablero& meta,
                  vector<int>& solucion) const
    {
        solucion.clear();

        // Evitar buscar soluciones imposibles.
        if (!inicio.tieneSolucion(meta))
        return false;

        // Cola de prioridad de estados pendientes.
        priority_queue<Nodo, vector<Nodo>,
                       CompararNodos> pendientes;

        // Tabla hash con el mejor costo de cada estado.
        unordered_map<string, int> mejorCosto;

        // Crear el nodo inicial.
        Nodo primero = {
            inicio,
            0,
            inicio.manhattan(meta),
            {}
        };

        pendientes.push(primero);

        mejorCosto[inicio.clave()] = 0;

        const string claveMeta = meta.clave();

        // Mientras existan estados por explorar.
        while (!pendientes.empty())
        {
            // Obtener el nodo de menor costo.
            Nodo actual = pendientes.top();
            pendientes.pop();

            string claveActual = actual.tablero.clave();

            // Ignorar rutas que ya fueron mejoradas.
            if (actual.g != mejorCosto.at(claveActual))
                continue;

            // Comprobar si encontramos la meta.
            if (claveActual == claveMeta)
            {
                solucion = actual.ruta;
                return true;
            }

            // Controlar la profundidad del arbol de busqueda.
            if (actual.g >= 31)
            continue;

            // Probar todos los movimientos posibles.
            for (int ficha = 1; ficha <= 8; ficha++)
            {
                Tablero siguiente = actual.tablero;

                // Ignorar movimientos no permitidos.
                if (!siguiente.mover(ficha))
                    continue;

                string claveSiguiente = siguiente.clave();

                int nuevoG = actual.g + 1;

                // Comprobar si ya conocemos este estado.
                auto encontrado =
                    mejorCosto.find(claveSiguiente);

                if (encontrado != mejorCosto.end() &&
                    encontrado->second <= nuevoG)
                {
                    continue;
                }

                // Registrar el mejor costo encontrado.
                mejorCosto[claveSiguiente] = nuevoG;

                // Crear un nuevo nodo sucesor.
                Nodo hijo = {
                    siguiente,
                    nuevoG,
                    siguiente.manhattan(meta),
                    actual.ruta
                };

                // Guardar el movimiento en la ruta.
                hijo.ruta.push_back(ficha);

                // Insertar el nodo en la cola.
                pendientes.push(hijo);
            }
        }

        // No se encontro una solucion.
        return false;
    }
};


// Registro de puntos. Cada victoria se guarda en una linea: alias|puntos|fecha.
class Puntuaciones
{
private:
    string archivo;
public:
    explicit Puntuaciones(const string& ruta = "puntuaciones.txt") : archivo(ruta) {}

    // Evitar alias vacios, separadores de archivo y caracteres de control.
    static bool aliasValido(const string& alias)
    {
        if (alias.empty() || alias.size() > 24) return false;
        bool visible = false;
        for (unsigned char c : alias)
        {
            if (c < 32 || c == 127 || c == '|') return false;
            if (!isspace(c)) visible = true;
        }
        return visible;
    }

    // Agregar una victoria al historial sin borrar las anteriores.
    bool guardar(const string& alias, int puntos) const
    {
        if (!aliasValido(alias) || puntos <= 0) return false;
        time_t ahora = time(nullptr);
        const tm* fecha = localtime(&ahora);
        if (!fecha) return false;
        ofstream salida(archivo, ios::app);
        if (!salida) return false;
        salida << alias << '|' << puntos << '|' << put_time(fecha, "%Y-%m-%d") << '\n';
        salida.close();
        return !salida.fail();
    }

    // Acumular puntos del mismo alias y ordenar de mayor a menor.
    vector<pair<string, long long>> reporte() const
    {
        ifstream entrada(archivo);
        map<string, long long> acumulados;
        string linea;
        while (getline(entrada, linea))
        {
            istringstream registro(linea);
            string alias, puntos, fecha;
            if (!getline(registro, alias, '|') || !getline(registro, puntos, '|') ||
                !getline(registro, fecha) || !aliasValido(alias) || fecha.empty()) continue;
            istringstream valor(puntos);
            int n; char extra;
            if (valor >> n && n > 0 && !(valor >> extra)) acumulados[alias] += n;
        }
        vector<pair<string, long long>> lista(acumulados.begin(), acumulados.end());
        sort(lista.begin(), lista.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
        return lista;
    }
};

// Clase abstracta: cada modo inicia su partida de manera diferente.
class ModoJuego
{
protected:
    Tablero tablero, meta;
    AlgoritmoAStar algoritmo;
public:
    virtual void jugar() = 0;
    virtual ~ModoJuego() = default;
    // Consultar los estados sin modificar directamente sus fichas.
    const Tablero& actual() const { return tablero; }
    const Tablero& objetivo() const { return meta; }
};

class JuegoManual : public ModoJuego
{
private:
    int nivel = 1, movimientos = 0, ayudas = 0;
    bool activo = false;
    string alias;
public:
    // Configurar el jugador y el nivel antes de comenzar.
    bool configurarPartida(const string& nombre, int dificultad)
    {
        if (!Puntuaciones::aliasValido(nombre) || (dificultad != 1 && dificultad != 2)) return false;
        alias = nombre; nivel = dificultad; return true;
    }

    // Nivel 1: distancia optima entre 3 y 10; nivel 2: entre 11 y 31.
    void jugar() override
    {
        meta.reiniciar();
        vector<int> ruta;
        do {
            tablero.mezclar(nivel == 1 ? 9 : 31);
            algoritmo.resolver(tablero, meta, ruta);
        } while (nivel == 1 ? (ruta.size() < 3 || ruta.size() > 10) : ruta.size() < 11);
        movimientos = ayudas = 0; activo = true;
    }

    // Contabilizar solamente movimientos legales.
    bool moverFicha(int ficha)
    {
        if (!activo || !tablero.mover(ficha)) return false;
        ++movimientos;
        if (tablero.ganado()) activo = false;
        return true;
    }

    // Consultar A* sin mover automaticamente la ficha.
    vector<int> sugerencia()
    {
        vector<int> ruta;
        if (activo && algoritmo.resolver(tablero, meta, ruta) && !ruta.empty()) ++ayudas;
        return ruta;
    }

    // Calcular puntos al ganar; los movimientos y las ayudas penalizan.
    int puntos() const { return max(1, nivel * 100 - movimientos * 2 - ayudas * 10); }
    int totalMovimientos() const { return movimientos; }
    int totalAyudas() const { return ayudas; }
    const string& jugador() const { return alias; }
    bool enJuego() const { return activo; }
    bool gano() const { return tablero.ganado() && movimientos > 0; }
};

class JuegoInteligente : public ModoJuego
{
private:
    vector<int> solucion;
    size_t paso = 0;
    bool calculada = false;
public:
    // Generar un estado inicial aleatorio y una meta ordenada.
    void jugar() override
    {
        tablero.mezclar(15); meta.reiniciar();
        solucion.clear(); paso = 0; calculada = false;
    }

    // Validar las dos cadenas antes de modificar el estado actual.
    bool configurarPartida(const string& inicio, const string& fin)
    {
        Tablero a, b;
        if (!a.configurar(inicio) || !b.configurar(fin)) return false;
        tablero = a; meta = b; solucion.clear(); paso = 0; calculada = false;
        return true;
    }

    // Buscar la secuencia optima con el algoritmo original.
    bool resolver()
    {
        paso = 0;
        calculada = algoritmo.resolver(tablero, meta, solucion);
        return calculada;
    }

    // Ejecutar solamente un movimiento de la ruta por cada clic.
    int siguiente()
    {
        if (!calculada || paso >= solucion.size()) return 0;
        int ficha = solucion[paso];
        if (!tablero.mover(ficha)) return 0;
        ++paso; return ficha;
    }
    size_t pasoActual() const { return paso; }
    size_t totalPasos() const { return solucion.size(); }
    bool puedeAvanzar() const { return calculada && paso < solucion.size(); }
};

#ifndef PUZZLE_TEST
// Audio precargado: cada efecto conserva su buffer y reproductor.
class AudioJuego
{
private:
    struct Efecto {
        sf::SoundBuffer buffer;
        std::optional<sf::Sound> sonido;
    };
    map<string, Efecto> efectos;
public:
    // Cargar una sola vez para evitar lectura del disco durante un movimiento.
    void cargar(const string& archivo, float volumen)
    {
        auto& e = efectos[archivo];
        if (!e.buffer.loadFromFile(archivo)) {
            cerr << "No se pudo cargar el sonido: " << archivo << '\n';
            return;
        }
        e.sonido.emplace(e.buffer);
        e.sonido->setVolume(volumen);
    }
    // Reproducir un efecto sin cortar otros efectos activos.
    void reproducir(const string& archivo)
    {
        auto it = efectos.find(archivo);
        if (it != efectos.end() && it->second.sonido) {
            it->second.sonido->stop();
            it->second.sonido->play();
        }
    }
    // Silenciar todos los efectos inmediatamente.
    void detener()
    {
        for (auto& par : efectos)
            if (par.second.sonido) par.second.sonido->stop();
    }
};
// Interfaz dibujada con SFML 3. No se utilizan controles nativos de Windows.
class InterfazGrafica
{
private:
    sf::RenderWindow ventana{sf::VideoMode({1050, 720}), "8 PUZZLE | A*", sf::Style::Titlebar | sf::Style::Close};
    sf::Font fuente;
    AudioJuego audio;
    JuegoManual manual;
    JuegoInteligente inteligente;
    Puntuaciones puntuaciones;
    ModoJuego* modo = &manual;
    int pantalla = 0, nivel = 1, foco = 0, sugerida = 0;
    bool sonido = true, rutaLista = false;
    string alias = "Jugador", inicio, meta = "123456780", mensaje;
    vector<pair<string, long long>> ranking;
    size_t pagina = 0;
    sf::Vector2f mouse;
    sf::Clock reloj;
    int fichaAnimada = 0, desde = 0, hasta = 0;
    const sf::Color fondo{17,13,24}, panel{31,23,43}, borde{72,53,92}, blanco{250,244,255}, gris{180,164,197}, azul{119,65,186}, verde{255,201,112};

    // Rectangulo redondeado dibujado como un poligono de cuatro esquinas.
    void caja(float x,float y,float w,float h,sf::Color color,float r=12,sf::Color linea=sf::Color::Transparent)
    {
        sf::ConvexShape forma(36);
        const float pi=3.14159265f;
        sf::Vector2f centros[4]={{x+w-r,y+r},{x+w-r,y+h-r},{x+r,y+h-r},{x+r,y+r}};
        for(int c=0;c<4;++c) for(int i=0;i<9;++i){
            float a=(-90.f+90.f*c+90.f*i/8.f)*pi/180.f;
            forma.setPoint(c*9+i,{centros[c].x+r*cos(a),centros[c].y+r*sin(a)});
        }
        forma.setFillColor(color); forma.setOutlineColor(linea);
        forma.setOutlineThickness(linea==sf::Color::Transparent?0.f:1.f); ventana.draw(forma);
    }
    // Mostrar texto con la fuente cargada; centrar cuando se solicita.
    void texto(const string& s,float x,float y,unsigned tam=18,sf::Color color=sf::Color::White,bool centro=false,bool negrita=false)
    {
        sf::Text t(fuente,s,tam); t.setFillColor(color);
        if(negrita) t.setStyle(sf::Text::Bold);
        auto b=t.getLocalBounds();
        t.setPosition({centro?x-b.position.x-b.size.x/2.f:x-b.position.x,centro?y-b.position.y-b.size.y/2.f:y-b.position.y});
        ventana.draw(t);
    }
    // Comprobar si el puntero se encuentra en un area interactiva.
    bool dentro(float x,float y,float w,float h) const
    { return mouse.x>=x && mouse.x<x+w && mouse.y>=y && mouse.y<y+h; }
    // Dibujar botones con estados activo, deshabilitado y hover.
    void boton(const string& s,float x,float y,float w,float h,bool activo=false,bool habilitado=true)
    {
        sf::Color c=activo?azul:sf::Color(49,36,66);
        if(!habilitado)c=sf::Color(38,29,50);
        else if(dentro(x,y,w,h))c=activo?sf::Color(137,78,205):sf::Color(70,49,93);
        caja(x,y,w,h,c,10,activo?sf::Color::Transparent:borde);
        texto(s,x+w/2,y+h/2,16,habilitado?blanco:gris,true,true);
    }
    // Dibujar una entrada editable con indicador de foco.
    void campo(const string& valor,float x,float y,float w,int id)
    {
        caja(x,y,w,42,fondo,8,foco==id?azul:borde);
        texto(valor+(foco==id?"|":""),x+12,y+12,16,blanco);
    }
    // Reproducir un efecto precargado si el usuario habilito el audio.
    void reproducirSonido(const char* archivo)
    {
        if (sonido) audio.reproducir(archivo);
    }
    // Activar o silenciar todos los efectos.
    void cambiarSonido()
    {
        sonido = !sonido;
        if (!sonido) audio.detener();
        else reproducirSonido("sonidos/menu.wav");
    }
    // Registrar las posiciones del movimiento para interpolar la animacion.
    void animar(const string& antes,int ficha)
    {
        fichaAnimada=ficha; desde=int(antes.find(char('0'+ficha))); hasta=int(antes.find('0')); reloj.restart();
    }
    bool animando() const { return fichaAnimada!=0 && reloj.getElapsedTime().asSeconds()<0.16f; }
    // Renderizar una ficha con sombra y color de sugerencia.
    void ficha(int n,float x,float y,bool ayuda,bool hover)
    {
        caja(x,y+5,126,126,sf::Color(10,7,15),15);
        sf::Color c=ayuda?sf::Color(123,78,21):hover?sf::Color(124,68,183):sf::Color(84,47,132);
        caja(x,y,126,126,c,15,ayuda?verde:sf::Color(151,101,205));
        caja(x+12,y+11,24,4,ayuda?verde:sf::Color(196,151,246),2);
        texto(to_string(n),x+63,y+63,50,blanco,true,true);
    }
    // Dibujar el tablero y desplazar la ficha animada sobre el hueco.
    void tablero()
    {
        string datos=modo->actual().clave(); bool anim=animando();
        caja(48,192,428,428,fondo,17,borde);
        for(int i=0;i<9;++i){
            float x=60+(i%3)*138,y=204+(i/3)*138;
            caja(x,y,126,126,sf::Color(24,17,35),15,borde);
            int n=datos[i]-'0';
            if(n && !(anim && n==fichaAnimada)) ficha(n,x,y,n==sugerida,pantalla==0&&manual.enJuego()&&dentro(x,y,126,126));
        }
        if(anim){ float t=min(1.f,reloj.getElapsedTime().asSeconds()/0.16f); t=t*t*(3-2*t);
            float x=60+138*((desde%3)*(1-t)+(hasta%3)*t), y=204+138*((desde/3)*(1-t)+(hasta/3)*t);
            ficha(fichaAnimada,x,y,false,false);
        }
    }
    // Dibujar una cuadricula pequena de la meta.
    void miniMeta(float x,float y)
    {
        Tablero vista; if(!vista.configurar(meta)) { texto("Meta incompleta",x,y,15,gris); return; }
        for(int i=0;i<9;++i){int n=meta[i]-'0';float a=x+(i%3)*42,b=y+(i/3)*42;
            caja(a,b,36,36,n?sf::Color(84,47,132):fondo,6,borde);
            if(n)texto(to_string(n),a+18,b+18,17,blanco,true,true);
        }
    }
    // Iniciar una partida manual conservando el modelo original.
    void nueva()
    {
        if(!manual.configurarPartida(alias,nivel)){mensaje="Escribe un alias valido (1 a 24 caracteres).";return;}
        modo=&manual; modo->jugar(); sugerida=fichaAnimada=0;
        mensaje="Ordena las fichas del 1 al 8. Haz clic junto al hueco.";
    }
    // Cambiar de pantalla y preparar el modo inteligente cuando corresponde.
    void cambiar(int p)
    {
        if (pantalla != p) reproducirSonido("sonidos/menu.wav");
        pantalla=p; foco=0; fichaAnimada=sugerida=0;
        if(p==0){modo=&manual; mensaje=manual.enJuego()?"Continua tu partida o inicia una nueva.":"Pulsa Nueva partida para jugar.";}
        if(p==1){modo=&inteligente; modo->jugar(); inicio=modo->actual().clave(); meta=modo->objetivo().clave(); rutaLista=false; mensaje="Configura el inicio y la meta; luego pulsa Resolver A*.";}
        if(p==2){ranking=puntuaciones.reporte();pagina=0;mensaje="Los puntos se acumulan por alias en puntuaciones.txt.";}
    }
    // Mover una ficha legal y registrar una sola victoria por partida.
    void moverManual(int i)
    {
        if(!manual.enJuego()||animando())return;
        string antes=manual.actual().clave(); int n=antes[i]-'0'; if(!n)return;
        if(!manual.moverFicha(n)){mensaje="Solo puedes mover una ficha junto al espacio vacio.";return;}
        animar(antes,n); sugerida=0; mensaje="Movimiento valido.";
        if(manual.gano()){
            int puntos=manual.puntos(); bool guardado=puntuaciones.guardar(manual.jugador(),puntos);
            mensaje="GANASTE! +"+to_string(puntos)+" puntos. "+(guardado?"Guardados.":"Error al guardar.");reproducirSonido("sonidos/victoria.wav");
        } else reproducirSonido("sonidos/movimiento.wav");
    }
    // Procesar la interaccion con botones, campos y tablero.
    void clic()
    {
        foco=0;
        if(dentro(32,83,200,42)){cambiar(0);return;}
        if(dentro(242,83,200,42)){cambiar(1);return;}
        if(dentro(452,83,200,42)){cambiar(2);return;}
        if(dentro(850,83,168,42)){cambiarSonido();return;}
        if(pantalla==2){if(dentro(752,581,112,36)&&pagina>0)--pagina; if(dentro(880,581,112,36)&&(pagina+1)*8<ranking.size())++pagina;return;}
        if(pantalla==0){
            if(dentro(540,236,440,42)){foco=1;return;}
            if(dentro(540,322,210,45)){if(nivel!=1) reproducirSonido("sonidos/menu.wav");nivel=1;return;}
            if(dentro(770,322,210,45)){if(nivel!=2) reproducirSonido("sonidos/menu.wav");nivel=2;return;}
            if(dentro(540,397,440,49)){nueva();if(manual.enJuego()) reproducirSonido("sonidos/nueva.wav");return;}
            if(dentro(540,458,440,49)&&manual.enJuego()&&!animando()){
                auto ruta=manual.sugerencia();if(!ruta.empty()){sugerida=ruta.front();reproducirSonido("sonidos/sugerencia.wav");mensaje="Mueve la ficha "+to_string(sugerida)+". Restan "+to_string(ruta.size())+" pasos optimos.";}return;
            }
            for(int i=0;i<9;++i)if(dentro(60+i%3*138,204+i/3*138,126,126)){moverManual(i);return;}
        } else {
            if(dentro(540,222,285,42)){foco=2;return;}
            if(dentro(540,302,285,42)){foco=3;return;}
            if(dentro(838,222,142,42)){Tablero t;t.mezclar(15);inicio=t.clave();rutaLista=false;return;}
            if(dentro(838,302,142,42)){meta="123456780";rutaLista=false;return;}
            if(dentro(700,390,280,46)){
                fichaAnimada=0;rutaLista=false;
                if(!inteligente.configurarPartida(inicio,meta)){mensaje="Usa nueve digitos del 0 al 8, sin repetir.";return;}
                if(!inteligente.resolver()){mensaje="No existe una solucion entre esos estados.";return;}
                rutaLista=true;mensaje=inteligente.totalPasos()?"Solucion optima: "+to_string(inteligente.totalPasos())+" movimientos.":"La meta ya esta alcanzada.";return;
            }
            if(dentro(700,448,280,46)&&rutaLista&&!animando()&&inteligente.puedeAvanzar()){
                string antes=modo->actual().clave();int n=inteligente.siguiente();if(n){animar(antes,n);reproducirSonido(inteligente.puedeAvanzar()?"sonidos/movimiento.wav":"sonidos/victoria.wav");mensaje=inteligente.puedeAvanzar()?"Ficha "+to_string(n)+" desplazada.":"META ALCANZADA!";}return;
            }
        }
    }
    // Capturar teclado ASCII de alias y configuraciones; impedir rutas obsoletas.
    void escribir(char32_t c)
    {
        string* s=foco==1?&alias:foco==2?&inicio:foco==3?&meta:nullptr;
        if(!s)return;
        if(c==8){if(!s->empty())s->pop_back();}
        else if(foco==1&&c>=32&&c<=126&&c!='|'&&s->size()<24)s->push_back(char(c));
        else if(foco!=1&&c>='0'&&c<='8'&&s->size()<9)s->push_back(char(c));
        if(foco!=1)rutaLista=false;
    }
    // Mostrar encabezado, tablero, controles y clasificacion.
    void dibujar()
    {
        ventana.clear(fondo);
        texto("8",34,17,38,verde,false,true);texto("PUZZLE",70,22,33,blanco,false,true);
        texto("A* / ESTRUCTURAS DE DATOS II",710,36,14,gris);
        boton("01  Manual",32,83,200,42,pantalla==0);boton("02  Inteligente",242,83,200,42,pantalla==1);boton("03  Ranking",452,83,200,42,pantalla==2);boton(sonido?"Sonido: ON":"Sonido: OFF",850,83,168,42);
        caja(32,143,986,493,panel,20,borde);
        if(pantalla==2){
            texto("Clasificacion de jugadores",56,164,27,blanco,false,true);
            texto("POS.",56,220,15,gris);texto("JUGADOR",160,220,15,gris);texto("PUNTOS",820,220,15,gris);
            if(ranking.empty())texto("Aun no hay puntuaciones. Gana una partida para comenzar.",56,284,20,gris);
            for(size_t i=pagina*8;i<min(ranking.size(),(pagina+1)*8);++i){float y=250+40.f*(i-pagina*8);caja(52,y,940,35,i%2?fondo:sf::Color(43,30,60),6);texto(to_string(i+1),65,y+8,16,verde);texto(ranking[i].first,160,y+8,16,blanco);texto(to_string(ranking[i].second),820,y+8,16,blanco);}
            boton("Anterior",752,581,112,36,false,pagina>0);boton("Siguiente",880,581,112,36,false,(pagina+1)*8<ranking.size());
        }else{
            texto(pantalla==0?"Tu tablero":"Tablero actual",50,158,22,blanco,false,true);tablero();
            caja(504,192,496,428,sf::Color(25,18,36),17,borde);
            if(pantalla==0){
                texto("ALIAS DEL JUGADOR",540,213,14,gris);campo(alias,540,236,440,1);
                texto("DIFICULTAD",540,298,14,gris);boton("Facil",540,322,210,45,nivel==1);boton("Dificil",770,322,210,45,nivel==2);
                boton("Nueva partida",540,397,440,49,true);boton("Sugerencia A*",540,458,440,49,false,manual.enJuego());
                texto("MOVIMIENTOS",540,535,13,gris);texto(to_string(manual.totalMovimientos()),540,558,29,blanco,false,true);
                texto("AYUDAS",696,535,13,gris);texto(to_string(manual.totalAyudas()),696,558,29,blanco,false,true);
                texto("PUNTOS",836,535,13,gris);texto(manual.enJuego()||manual.gano()?to_string(manual.puntos()):"--",836,558,29,verde,false,true);
            }else{
                texto("INICIO (0 = hueco)",540,202,14,gris);campo(inicio,540,222,285,2);boton("Aleatorio",838,222,142,42);
                texto("META PERSONALIZADA",540,282,14,gris);campo(meta,540,302,285,3);boton("Ordenada",838,302,142,42);
                texto("META",540,368,14,gris);miniMeta(540,390);
                boton("Resolver A*",700,390,280,46,true);boton("Siguiente paso",700,448,280,46,false,rutaLista&&inteligente.puedeAvanzar());
                texto("PASO",540,535,13,gris);texto(rutaLista?to_string(inteligente.pasoActual())+" / "+to_string(inteligente.totalPasos()):"--",540,558,27,blanco,false,true);
                texto("MANHATTAN",755,535,13,gris);texto(rutaLista?to_string(modo->actual().manhattan(modo->objetivo())):"--",755,558,27,verde,false,true);
            }
        }
        caja(32,651,986,45,sf::Color(44,31,28),10,sf::Color(116,79,40));texto(mensaje,48,665,17,blanco);
        ventana.display();
    }
public:
    // Cargar una fuente local del sistema y comenzar el bucle de eventos.
    int ejecutar()
    {
        if(!fuente.openFromFile("C:/Windows/Fonts/segoeui.ttf")&&!fuente.openFromFile("C:/Windows/Fonts/arial.ttf")&&!fuente.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")){
            cerr<<"No se pudo cargar una fuente del sistema.\n";return 1;
        }
        audio.cargar("sonidos/movimiento.wav", 72.f);
        audio.cargar("sonidos/sugerencia.wav", 70.f);
        audio.cargar("sonidos/victoria.wav", 80.f);
        audio.cargar("sonidos/menu.wav", 60.f);
        audio.cargar("sonidos/nueva.wav", 68.f);
        ventana.setFramerateLimit(60);nueva();
        while(ventana.isOpen()){
            while(const auto e=ventana.pollEvent()){
                if(e->is<sf::Event::Closed>())ventana.close();
                else if(const auto* m=e->getIf<sf::Event::MouseButtonPressed>()){
                    if(m->button==sf::Mouse::Button::Left){mouse=ventana.mapPixelToCoords(m->position);clic();}
                }else if(const auto* t=e->getIf<sf::Event::TextEntered>())escribir(t->unicode);
            }
            if(!ventana.isOpen())break;
            mouse=ventana.mapPixelToCoords(sf::Mouse::getPosition(ventana));dibujar();
        }
        return 0;
    }
};
// Funcion principal: inicializar aleatorios y ejecutar la interfaz.
int main(){srand(static_cast<unsigned>(time(nullptr)));InterfazGrafica interfaz;return interfaz.ejecutar();}
#endif

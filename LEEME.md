# NetGenius

**Multijugador online para Commander Keen 1 a 6.** NetGenius es una versión modificada de [Commander Genius](https://gitlab.com/Dringgstein/Commander-Genius) 3.6.4 que agrega juego en red, Deathmatch y armas al estilo de NetKeen.

*[Read in English](README.md)*

## Qué puedes hacer

- **Deathmatch** de hasta 8 jugadores, todos contra todos o Rojo contra Azul, con 100 de salud, bombas, disparo rápido y triple, daño doble y escudos.
- **CO-OP** de hasta 4 jugadores en los episodios originales.
- **Partidas locales** en un solo PC, en CO-OP o Deathmatch, con el estado de todos en pantalla.
- **Mirar**: hasta 4 personas más pueden ver la partida y esperar su turno.
- **Chat, tabla de puntajes, nombres, personajes y votaciones** (mapa, siguiente mapa, límites, expulsar).
- **Servidor dedicado** con ciclo de mapas, consola, bloqueos y reinicio automático.

Keen Dreams no tiene multijugador.

## Qué necesitas

1. Windows 10 u 11 de 64 bits, o Linux (mira [Linux](#linux-beta)).
2. Los archivos del juego. **NetGenius no incluye ningún Commander Keen.**
   - Keen 1 y Keen 4 tienen versiones shareware gratuitas.
   - Keen 2, 3, 5 y 6 son comerciales: necesitas tu propia copia.

## Instalar

1. Descarga el zip de NetGenius desde la página **Releases** y extrae todo en una carpeta. No saques `NetGenius.exe` de ahí.
2. Abre `NetGenius.exe` una vez y ciérralo. Eso crea `Documentos\NetGenius`.
3. Pon cada juego en su propia carpeta dentro de `Documentos\NetGenius\games`, por ejemplo `Documentos\NetGenius\games\keen1` y `Documentos\NetGenius\games\keen4`.
4. Abre NetGenius otra vez. Tus juegos aparecen en la lista.

## Linux (beta)

Necesitas un PC de 64 bits (x86_64) con Ubuntu 22.04, Debian 12 o algo más nuevo. Los jugadores de Linux y de Windows pueden jugar juntos.

1. Descarga `NetGenius-1.0.2-linux.tar.gz` desde la página **Releases** y extráelo: `tar xzf NetGenius-1.0.2-linux.tar.gz`. Ya trae las bibliotecas que necesita.
2. Abre `./NetGenius` una vez y ciérralo. Eso crea la carpeta `NetGenius` en tu carpeta personal.
3. Pon cada juego en su propia carpeta dentro de `~/NetGenius/games`, por ejemplo `~/NetGenius/games/keen1`.

El resto de esta guía es igual, con archivos `.sh` en vez de `.bat`: `./connect.sh`, `./spectate.sh`, `./host.sh` y `./startserver.sh`, que también funciona en un servidor sin pantalla. Abre `./add-to-menu.sh` si quieres tener NetGenius en tu menú de programas.

En Linux, NetGenius te avisa cuando hay una versión nueva, pero la descargas tú. El servidor dedicado sí se actualiza solo.

## Jugar online

**Entrar a una partida:** abre `connect.bat`, escribe la dirección IP del servidor y pulsa Enter. Si tienes el mismo juego que el servidor, se abre solo. Usa `spectate.bat` para entrar solo a mirar.

**Crear una partida y jugar:** abre `host.bat`, elige un juego de la lista, elige **New Game**, la cantidad de jugadores y luego **CO-OP** o **DEATHMATCH**. Dales tu dirección IP a los demás.

**Servidor dedicado:** edita `server.cfg` (viene preparado para Deathmatch con una carpeta de juego llamada `keen1`) y luego abre `startserver.bat`. Escribe `HELP` en la consola para ver todos los comandos y `QUIT` para cerrarlo.

**Para jugar por internet, quien crea la partida debe abrir el puerto UDP 7777** en su router y permitir NetGenius en el firewall de Windows. Quienes solo entran no tienen que abrir nada.

**Con un lanzador:** [NukemNet](https://nukemnet.com/downloads) te da un chat y una lista de salas, y abre el juego a todos. Mira [Jugar NetGenius con NukemNet](NUKEMNET_ES.md). También lo recomendamos para otros juegos retro.

### Salas online

Haz clic en **Online rooms** en la lista de juegos para jugar sin escribir direcciones IP.

- **Crear una sala** (*Create a room*): recibes un código, por ejemplo `K7MN-4QRT`. Envíalo a tus amigos, elige un juego y ábrelo. Las salas comienzan **privadas**: solo entra quien tiene el código. Puedes hacer **pública** la tuya para que salga en la lista.
- **Entrar a una sala:** elige una de la lista o escribe el código.

| Conexión | Qué hace |
|---|---|
| Automatic | Prueba UPnP y la conexión directa. Si no funcionan, usa el relay |
| Direct | El ping más bajo. Abres el puerto UDP 7777 a mano |
| UPnP | El ping más bajo. Tu router abre el puerto solo, si lo permite |
| Relay | No hay que abrir puertos y los jugadores no ven tu IP. El ping es más alto |

Entrar por IP funciona igual que antes.

## Teclas iniciales

| Acción | Tecla |
| --- | --- |
| Moverse | Flechas |
| Saltar | Ctrl izquierdo |
| Pogo | Alt izquierdo |
| Disparar | Espacio |
| Lanzar bomba (Deathmatch) | B |
| Chat / chat de equipo | T / Y |
| Tabla de puntajes | Tab |
| Entrar a jugar o mirar | J |
| Cámara libre (espectadores) | F |
| Menú | Esc |

Se cambian en **Configure**, en el menú principal. El nombre y el personaje están en **Player Setup**. **Local Skins**, en el mismo menú, tiene los personajes de los jugadores 2 a 8 para Deathmatch en un solo computador (Keen 4 a 6). **UP/DOWN VIEW** elige si Arriba y Abajo también mueven la vista en Deathmatch. **35 FPS (DOS)** (Keen 4 a 6) y **23 FPS (DOS)** (Keen 1 a 3) dibujan el juego con los mismos cuadros por segundo que el original en DOS: solo cambian lo que ves tú, nunca la velocidad ni a los demás jugadores.

## Opciones del servidor

Van en `server.cfg`, una por línea. Casi todas sirven también al abrir el programa, con un guion delante, por ejemplo `NetGenius.exe -server -game keen4 -mode dm -fraglimit 20`.

| Opción | Valores | Qué hace |
| --- | --- | --- |
| `port` | 7777 | Puerto UDP (la opción `-port` al abrir el programa le gana a este archivo) |
| `connection` | ip | `ip` = sin sala, como siempre. `auto`, `direct`, `upnp` o `relay` = abre una sala con código |
| `public` | 0 | 1 = muestra la sala en la lista pública |
| `roomname` | | Nombre de la sala en la lista |
| `mode` | `dm`, `coop` | Deathmatch o CO-OP |
| `game` | nombre de carpeta | Carpeta dentro de `Documentos\NetGenius\games` |
| `levels` | `1 2 3` | Primer nivel y ciclo de mapas (con comas al abrir el programa: `-levels 1,2,3`) |
| `players` | hasta 8 (`dm`) o 4 (`coop`) | Cupos |
| `fraglimit` | 0 a 100 | Muertes para ganar, 0 = sin límite |
| `timelimit` | 0 a 60 | Minutos por ronda, 0 = sin límite |
| `monsters` | 0, 1 | Monstruos en Deathmatch |
| `suicide` | 0, 1 | Morir solo resta un punto (hasta -100) |
| `items` | `fast`, `normal`, `off` | Reaparición de objetos |
| `ammo` | 5, 10, 99 | Munición inicial |
| `shield` | 0, 2, 3, 5 | Segundos de protección al reaparecer (las espinas y otras trampas matan igual) |
| `lives` | 0, 1, 3, 5, 9 | Vidas en Deathmatch, 0 = infinitas |
| `teams` | 0, 1 | Rojo contra Azul |
| `run` | 0, 1 | La tecla RUN (Shift izquierdo): 0 = no hace nada, 1 = funciona |
| `cooplives` | 1, 2, 3, 4, 5, 9 | Vidas en CO-OP |
| `cheats` | 0, 1 | Permitir trucos en CO-OP |
| `maxping` | milisegundos | Expulsa a quien supere ese ping, 0 = sin límite |
| `maxspec` | 0 a 4 | Espectadores permitidos |
| `specchat` | 0, 1 | 0 = los espectadores solo hablan entre ellos |
| `votes` | 0, 1 | Los jugadores pueden votar con `!vote` |
| `autoupdate` | 0, 1 | 1 = el servidor dedicado instala solo las versiones nuevas |

En el chat, `!help` muestra las votaciones disponibles.

## Preguntas frecuentes

**Mi juego no aparece en la lista.**
Revisa que sus archivos estén directamente en `Documentos\NetGenius\games\<nombre>` y no en otra carpeta dentro de esa.

**No se conecta al servidor.**
Revisa la dirección IP y que quien creó la partida haya abierto el puerto 7777 **UDP** (no TCP) y permitido NetGenius en el firewall. Si todos están en la misma casa, usen la IP local, que suele empezar con `192.168.`.

**"REJECTED BY SERVER".**
El mensaje dice el motivo. Lo normal es que el servidor esté lleno o que tu versión de NetGenius o del juego sea distinta. Todos deberían usar la misma versión de NetGenius y del juego (en Keen 3, la 1.31).

**¿El servidor me envía el juego si no lo tengo?**
Solo las carpetas de Keen 1 y Keen 4. Keen 2, 3, 5 y 6 son comerciales y nunca se envían.

**¿Por qué no puedo elegir CO-OP en un pack de NetKeen?**
Esos mapas se hicieron solo para Deathmatch.

**¿Puedo guardar una partida online?**
No. Guardar y cargar están desactivados mientras creas una partida o estás conectado. Funcionan en las partidas CO-OP de un solo PC.

**¿Por qué mi nombre tiene un número, como PLAYER2?**
Porque alguien en el servidor ya usa ese nombre.

**¿Hay lag?**
Tu Keen responde de inmediato, pero un ping alto igual afecta los combates. Lo que más ayuda es un servidor cercano a todos.

**¿Cómo sé si hay una versión nueva?**
No tienes que hacer nada: al abrir NetGenius, el juego le pregunta a GitHub cuál es la versión más nueva, la descarga, la instala y se vuelve a abrir. Tus juegos, tu nombre y `server.cfg` quedan como están. Desmarca **Automatic updates** en la lista de juegos si no quieres esto. Si entras a un servidor que tiene un NetGenius más nuevo, el tuyo se actualiza y vuelve a entrar.

**¿Los servidores se actualizan solos?**
Los servidores dedicados sí, en Windows y Linux, desde la versión 1.0.2. El servidor busca una versión nueva al abrirse y cada hora, la descarga mientras la gente juega y la instala cuando no hay nadie conectado: se cierra y se vuelve a abrir con el mismo `server.cfg`. Escribe `AUTOUPDATE OFF` en su consola si no quieres esto, y `AUTOUPDATE ON` para activarlo otra vez. Tu elección queda guardada en `server.cfg`. Si abres la partida con `host.bat`, NetGenius se actualiza como el de cualquier jugador.

**El servidor se cerró o algo se ve mal. ¿Qué envío?**
Cierra primero el servidor y después los demás juegos. Cuenta el juego, el mapa y qué hacías, y adjunta una captura y el archivo `Documentos\NetGenius\NGLog.html`. Revisa antes ese archivo, porque puede contener nombres de carpetas de tu PC.

**Windows dice que no reconoce el programa.**
NetGenius no tiene firma digital de pago, así que SmartScreen puede avisar. Usa solo copias descargadas de este repositorio.

## Créditos y licencia

- NetGenius, por **Noldor Ranzou**.
- Basado en [Commander Genius](https://gitlab.com/Dringgstein/Commander-Genius), de Gerstrong y el equipo de Commander Genius.
- Armas y objetos de Deathmatch inspirados en [NetKeen](https://keenwiki.shikadi.net/wiki/NetKeen) (2010-2013), de **Lemm** (Owen P.).
- Commander Keen fue creado por id Software. NetGenius es un proyecto de fans, no oficial y sin relación con los dueños de Commander Keen.

**Gráficos de NetKeen dentro de NetGenius**

- La bomba, su explosión y las poses al lanzarla de Keen 4 a 6, el láser de las torretas y los dibujos del panel de Deathmatch vienen de NetKeen, de **Lemm** y **Ceilick**. La bomba gris de Keen 1 a 3 es propia de NetGenius.
- Los 11 personajes adicionales de Keen 4 a 6 también vienen de NetKeen. **Ceilick** hizo sus sprites de jugador adicionales.

**Packs de mapas de NetKeen** (no vienen en el programa)

- **Ceilick**: casi todos los mapas, y pruebas.
- **Quillax**: niveles extra de los packs de Keen 4, Keen 6, Vorticons y Keen Dreams.
- **El canal IRC de Commander Keen**: mapas y pruebas.
- **Andy Durdin, Levellass, Mink** y otros: ingeniería inversa y herramientas usadas para crear NetKeen. **Peter Matjeschk**: investigación de cómo se comporta Keen.

Los gráficos, mapas y música de NetKeen pertenecen a sus autores. Si eres uno de ellos y quieres cambiar o quitar algo, abre un issue aquí.

El código se distribuye con la licencia GNU GPL versión 2, la misma de Commander Genius. Mira [COPYRIGHT](COPYRIGHT). Esa licencia cubre el código, no los juegos de Commander Keen ni sus gráficos, música y nombres, ni los gráficos y mapas de NetKeen.

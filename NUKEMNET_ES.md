# Jugar NetGenius con NukemNet

*[Read in English](NUKEMNET.md)*

[NukemNet](https://nukemnet.com) es un programa gratuito, de aaBlueDragon, para jugar juegos clásicos online. Tiene un chat y una lista de salas abiertas, y abre el juego a todos los de la sala, así que nadie tiene que escribir direcciones IP.

**[Descargar NukemNet](https://nukemnet.com/downloads)**. Para NetGenius necesitas la versión de Windows.

**También lo recomendamos para otros juegos retro.** Admite casi 300 juegos, ediciones y demos, como Duke Nukem 3D, Doom, Quake, Blood, Shadow Warrior, Heretic, Descent, Warcraft II, Command & Conquer y el NetKeen original. NukemNet no reemplaza tu propia copia de cada juego.

## Prepararlo (una sola vez)

Lo hacen todos los jugadores, no solo quien crea la sala.

1. Instala NetGenius y pon tus juegos de Keen en `Documentos\NetGenius\games`, como explica el [LEEME](LEEME.md#instalar). Comprueba primero que NetGenius abra bien por su cuenta.
2. Descarga NukemNet y extrae todo en su propia carpeta. Ábrelo una vez y ciérralo.
3. Copia `netgenius.js` en la carpeta `user\gamedefs`, dentro de la carpeta de NukemNet. Si `gamedefs` no existe, créala. El archivo viene con NetGenius, en la carpeta `nukemnet`.
4. Abre NukemNet y entra a **Settings > Games**. Elige **NetGenius**, elige una versión (**Deathmatch** o **CO-OP**) y selecciona la carpeta donde está `NetGenius.exe`. Haz lo mismo con la otra versión.

`netgenius.js` es un script que NukemNet ejecuta. Usa solo el que viene con NetGenius.

## Crear una sala

1. Pulsa **Host game** y elige **NetGenius**.
2. Elige la versión:
   - **Deathmatch**: 12 lugares, 8 jugadores y 4 espectadores.
   - **CO-OP**: 8 lugares, 4 jugadores y 4 espectadores.
3. En **Game Folder**, escribe el nombre de la carpeta que está dentro de `Documentos\NetGenius\games`, por ejemplo `keen1` o `keen4`. Así la partida empieza sola. Si lo dejas vacío, elige el juego en NetGenius y empieza con **New Game**.
4. Cambia las demás opciones si quieres, crea la sala y espera a los jugadores.
5. Pulsa **Start**.

## Entrar a una sala

1. Elige una sala de NetGenius en la lista y entra.
2. Espera a que quien la creó empiece la partida. También puedes entrar cuando ya empezó.

Necesitas la misma carpeta de juego que quien creó la sala. Si no la tienes, NetGenius puede descargar de esa persona las carpetas de Keen 1 y Keen 4. Keen 2, 3, 5 y 6 son comerciales y nunca se envían.

## Opciones

| Opción | Quién | Qué hace |
| --- | --- | --- |
| Game Folder | Quien crea la sala | Juego o pack de mapas |
| Dedicated Server | Quien crea la sala | Solo abre el servidor y no juega. Hay que llenar Game Folder |
| Votes | Quien crea la sala | Permite votar con `!vote`. **Márcala si quieres votaciones** |
| Max Ping | Quien crea la sala | Expulsa a quien supere ese ping, 0 = sin límite |
| Levels | Quien crea la sala, Deathmatch | Primer nivel y ciclo de mapas, por ejemplo `1,2,3` |
| Kills, Minutes | Quien crea la sala, Deathmatch | Límites de cada ronda, 0 = sin límite |
| Monsters, Suicide Penalty, Item Respawn, Start Ammo, Shield Time, Lives | Quien crea la sala, Deathmatch | Lo mismo que en las [opciones del servidor](LEEME.md#opciones-del-servidor) |
| Teams | Quien crea la sala, Deathmatch | Rojo contra Azul |
| Team | Cada jugador | Red (rojo) o Blue (azul). Solo aparece si se marcó Teams |
| CO-OP Lives, Cheats | Quien crea la sala, CO-OP | Vidas iniciales, y si se permiten trucos |
| Spectator | Cada jugador | Entrar solo a mirar. En el juego, pulsa `J` para pedir turno |

Si hay más personas que cupos para jugar, juegan las primeras que se conectan y las demás miran.

## Problemas

**NetGenius no aparece en la lista de juegos.** Revisa que `netgenius.js` esté en `user\gamedefs`, y no en otra carpeta, y reinicia NukemNet.

**Los demás no pueden conectarse.** Permite NetGenius y NukemNet en el firewall de Windows. En la sala, quien la creó puede probar las opciones **STUN** o **relay** de NukemNet. Si no funciona, tiene que abrir el puerto UDP 7777 en su router.

**"REJECTED BY SERVER".** Todos deben usar la misma versión de NetGenius y los mismos archivos del juego.

**Elegí CO-OP y empezó en Deathmatch.** Los packs de mapas de NetKeen solo tienen mapas de Deathmatch.

NukemNet es un proyecto aparte, con su propia licencia y condiciones. Para dudas sobre el programa, mira su [documentación](https://gitlab.com/aabluedragon/NukemNet/-/wikis/home) (en inglés).

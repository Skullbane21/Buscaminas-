# Buscaminas ++

Réplica del clásico juego de **Buscaminas** desarrollada en **C++** como proyecto académico, incorporando colores, efectos de sonido, guardado de partidas y registro de victorias en consola.

## Estado del proyecto
Proyecto académico. No cuenta con una licencia específica por el momento.

## Tecnologías y requisitos previos
* **Lenguaje:** C++
* **Librería externa:** `miniaudio.h` (para la reproducción de efectos de sonido)
* **Requisitos previos:** 
  * **Para jugar directamente:** Sistema operativo Windows (para ejecutar el archivo `.exe`). No requiere tener ningún IDE instalado.
  * **Para compilar o modificar el código:** Un entorno de desarrollo o compilador compatible con C++ (por ejemplo, **Dev-C++**).
* **Variables de entorno:** No requiere variables de entorno ni archivos de configuración adicionales.

## Instalación y ejecución
1. Descarga la carpeta `Proyecto` en su totalidad en tu equipo, conservando su estructura interna (es fundamental mantener juntos el ejecutable, los archivos `.txt` y la carpeta `sonidos/`).
2. **Para jugar:** Haz doble clic sobre el archivo `Buscaminas++.exe` (o ejecútalo desde la consola).
3. **Para editar o recompilar (opcional):** Abre `Buscaminas++.C++` en tu IDE de preferencia (como **Dev-C++**) y compila nuevamente el código.

## Cómo se usa
El juego se controla de forma interactiva desde la **consola**. Las jugadas y acciones del usuario se capturan mediante las entradas por consola gestionadas por las funciones del código fuente.

Durante la ejecución, el programa interactúa con los archivos locales para:
* Guardar y continuar partidas mediante `partida_guardada.txt`.
* Registrar el historial de partidas ganadas en `records.txt`.
* Reproducir los efectos de sonido ubicados dentro de la carpeta `sonidos/` a través de `miniaudio.h`.

## Estructura del proyecto

```text
Proyecto/
├── Buscaminas++.exe     # Ejecutable principal del juego
├── Buscaminas++.C++     # Código fuente del juego
├── miniaudio.h          # Librería externa para el manejo de audio
├── partida_guardada.txt # Archivo para guardar el estado de partidas
├── records.txt          # Historial de partidas ganadas
├── README.md            # Documentación del proyecto
└── sonidos/             # Carpeta con los efectos de sonido del juego
```

## Autoría y referencias
* **Autoría:** Proyecto desarrollado con fines académicos.
* **Referencias:** Durante el desarrollo de algunas funciones se realizaron consultas en [Stack Overflow](https://stackoverflow.com/).

## INTEGRANTES
* Juan Diego Cruz Pardo jcruzpar@unal.edu.co

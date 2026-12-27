# WTR VOCAL 0.1 (proyecto base)

## Compilar en Windows
Requisitos: Visual Studio 2022 (C++ de escritorio), CMake 3.22+, Git e internet (CMake descarga JUCE 8.0.4).

    cmake -B build -G "Visual Studio 17 2022" -A x64
    cmake --build build --config Release --target WtrVocal_VST3

Copiar `build/WtrVocal_artefacts/Release/VST3/WTR VOCAL.vst3` a `C:\Program Files\Common Files\VST3\`.

AAX: target `WtrVocal_AAX` (sin probar). Requiere Pro Tools Developer para probar y firma PACE para el Pro Tools comercial.

## Estado
Hecho: siete módulos en orden fijo, bypass por módulo, parámetros automatizables, guardado de estado en el proyecto del DAW.
Pendiente: interfaz de rack (ahora es la genérica de JUCE), medidores, reordenar módulos, presets de usuario, A/B, Undo/Redo, gráfico de EQ, British E, 64 bits, calibración.

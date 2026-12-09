# Engine
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![CMake](https://img.shields.io/badge/CMake-3.28+-064e8b.svg)](https://cmake.org)
[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org)
[![OpenGL](https://img.shields.io/badge/OpenGL-3.3+-5586a4.svg)](https://opengl.org)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()

Кроссплатформенная C++ библиотека, реализующая функционал игрового движка.
## Возможности
- **Кроссплатформенный рендеринг** через OpenGL 3.3
- **Единый шейдерный конвейер** с компиляцией из GLSL 450 в SPIR-V и кросс-компиляцией под целевой графический API
- **Поддержка TrueType шрифтов**
- **Загрузка популярных форматов изображений**
- **Обработка ввода** (клавиатура, мышь)
- **Плагинная система** со статической и динамической загрузкой
- **Интеграция через CMake**
- **Симуляция физики** (2д)
- **Математическая библиотека** (базовые компоненты)
## Зависимости
| Название                                                   | Предназначение |
|:-----------------------------------------------------------|:---------------|
| [GLFW](https://www.glfw.org/)                              | Обработка окна и событий ввода |
| [FreeType](https://freetype.org/)                          | Загрузка шрифтов               |
| [GLAD](https://github.com/dav1dde/glad)                    | Линковка функций OpenGL        |
| [stb_image](https://github.com/nothings/stb)               | Загрузка изображений из файла  |
| [glslang](https://github.com/KhronosGroup/glslang)         | Компиляция шейдеров GLSL 450 в SPIR-V                 |
| [SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross) | Кросс-компиляция SPIR-V в шейдерный язык целевого API |
___
# Требования
## Для сборки
- CMake 3.28+
- C++17-совместимый компилятор
- Доступ к интернету при первой конфигурации (для загрузки зависимостей через CMake `FetchContent`)
## Для использования
- Поддержка OpenGL 3.3
___
# Сборка
## Windows
```bash
# Вариант 1: Использовать готовый скрипт
GenerateRelease.bat
# Вариант 2: Вручную
cmake . -B build
cmake --build build --config Release
```
## Linux
```bash
cmake . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```
____
# Подключение
Пример подключения к CMake-проекту
```cmake
list(APPEND CMAKE_PREFIX_PATH "полный путь до корневой директории")

find_package(Engine REQUIRED)

add_executable(...)

target_link_libraries(... PRIVATE Engine::Engine)
```
___
# Примеры
Примеры проектов, использующих библиотеку, можно найти в папке examples.

Для сборки демонстрационных проектов необходимо перевести опцию BUILD_EXAMPLES в ON при сборке библиотеки.
```bash
cmake . -B build -DBUILD_EXAMPLES=ON
```
Для запуска приложения необходимо перейти в директорию `Engine/examples/{ExampleName}` и из неё запустить исполняемый файл `Engine/build/Release/examples/{ExampleName}`.

Ниже представлена таблица с описанием каждого демонстрационного проекта
| Название   | Описание                             |
|:-----------|:-------------------------------------|
| FruitMerge | Двумерная игра по объединению шаров |
| Simple3D   | Демонстрация рендеринга инстанцированных трёхмерных объектов |
___
# Лицензия
Проект распространяется под лицензией MIT. [LICENSE](LICENSE)

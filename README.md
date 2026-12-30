# Engine
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![CMake](https://img.shields.io/badge/CMake-3.28+-064e8b.svg)](https://cmake.org)
[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org)
[![OpenGL](https://img.shields.io/badge/OpenGL-3.3+-5586a4.svg)](https://opengl.org)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()

Кроссплатформенная C++ библиотека, реализующая функционал игрового движка.
## Возможности
- **Модульная архитектура** (`Math`, `Core`, `System`, `Physics`, `Graphics`) с возможностью сборки как единой библиотеки, так и отдельных компонентов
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
| Название                                                   | Модуль   | Способ поставки | Предназначение |
|:-----------------------------------------------------------|:---------|:----------------|:---------------|
| [GLFW](https://www.glfw.org/)                              | System   | FetchContent    | Обработка окна и событий ввода |
| [FreeType](https://freetype.org/)                          | Graphics | FetchContent    | Загрузка шрифтов               |
| [glslang](https://github.com/KhronosGroup/glslang)         | Graphics | FetchContent    | Компиляция шейдеров GLSL 450 в SPIR-V                 |
| [SPIRV-Cross](https://github.com/KhronosGroup/SPIRV-Cross) | Graphics | FetchContent    | Кросс-компиляция SPIR-V в шейдерный язык целевого API |
| [GLAD](https://github.com/dav1dde/glad)                    | Graphics | Встроен в deps/ | Объявление функций OpenGL      |
| [stb_image](https://github.com/nothings/stb)               | Graphics | Встроен в deps/ | Загрузка изображений из файла  |
___
# Требования
## Для сборки
- CMake 3.28+
- C++17-совместимый компилятор
- Доступ к интернету при первой конфигурации (для загрузки зависимостей через CMake `FetchContent`)
## Для использования
- Поддержка OpenGL 3.3
___
# CMake
## Основные опции
| Опция                        | По умолчанию | Описание |
|:-----------------------------|:-------------|:---------|
| `BUILD_ENGINE_MONOLITHIC`    | `ON`         | Сборка единой библиотеки `Engine` со всеми модулями |
| `BUILD_ENGINE_MODULE_<NAME>` | `OFF`        | Выборочная сборка модулей (`MATH`, `CORE`, `SYSTEM`, `PHYSICS`, `GRAPHICS`) при `BUILD_ENGINE_MONOLITHIC=OFF` |
| `BUILD_SHARED`               | `ON`         | Сборка динамических или статических библиотек    |
| `BUILD_WITH_OPENGL_3_3`      | `ON`         | Включение бэкенда OpenGL 3.3 в модуле `Graphics` |
| `BUILD_WITH_GLFW`            | `OFF` для Android, iOS, иначе `ON` | Включение бэкенда GLFW в модуле `SYSTEM` |
| `BUILD_WITH_PCH`             | `ON`         | Использование предкомпилированных заголовков     |
| `BUILD_EXAMPLES`             | `OFF`        | Сборка демонстрационных проектов (требует `BUILD_ENGINE_MONOLITHIC=ON`) |
## Сборка Windows
```bash
# Вариант 1: Использовать готовый скрипт (собирает с примерами)
GenerateRelease.bat
# Вариант 2: Вручную
cmake . -B build -DBUILD_SHARED=OFF
cmake --build build --config Release
```
## Сборка Linux/MacOS
```bash
cmake . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED=OFF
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
Для запуска приложения необходимо перейти в директорию `Engine/examples/{ExampleName}` и из неё запустить исполняемый файл `Engine/build/static/Release/examples/{ExampleName}`.

Ниже представлена таблица с описанием каждого демонстрационного проекта
| Название   | Описание                            |
|:-----------|:------------------------------------|
| FruitMerge | Двумерная игра по объединению шаров |
| Simple3D   | Демонстрация рендеринга инстанцированных трёхмерных объектов |
| TowerCrash | Аркадная игра с разрушением башен при помощи рогатки и 2D-физики |
___
# Лицензия
Проект распространяется под лицензией MIT. [LICENSE](LICENSE)

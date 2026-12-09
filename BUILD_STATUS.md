# Itemzflow PS5 Fork - Build Status Documentation

## Цель (Goal)
Создать форк Itemzflow (PS4 homebrew home menu от LightningMods) с дизайном в стиле PS5 Home Menu и настроить GitHub Actions CI/CD для автоматической сборки ELF/SELF/PKG файлов.

## Что реализовано (Implemented)

### PS5 UI System (source/)
- **GLES2_ps5_background.cpp** - Динамичный фон: слои радиальных градиентов, 4 анимированных волновых кольца, 12 частиц боке, виньета, зернистость пленки, гамма-коррекция
- **GLES2_ps5_tiles.cpp** - Рендерер горизонтальной полосы приложений: стеклянные пилюлевидные кнопки, подсказки DualSense, toast-уведомления (slide-in из правого верхнего угла, 3с отображение), lerp factor 0.15 для плавной анимации выбора
- **ps5_icons.cpp** - 10 процедурных иконок (DrawCircle, DrawLine, DrawRoundedRect, DrawTriangle) - без ассет-пайплайна
- **ps5_ui.cpp** - State machine PS5 UI: обработка ввода, выбор приложений, hero-секция, модальные окна поиска/настроек, toasts, информация о хранилище, переключение видов
- **main.cpp** - Modified entry point calling PS5UI_Render()

### Shaders (shaders/)
- ps5_background.vert/frag - Фон с анимированными градиентами и волнами
- ps5_tile.vert/frag - Тайлы приложений с эффектом стекла
- ps5_pill_button.vert/frag - Стеклянные пилюлевидные кнопки
- ps5_button_prompt.vert/frag - Подсказки кнопок DualSense
- ps5_toast.vert/frag - Toast-уведомления

### GitHub Actions Workflow (.github/workflows/build.yml)
- Multi-job: build, lint (clang-tidy), test-build matrix (Debug/Release)
- OpenOrbis toolchain v0.5.4 (toolchain-llvm-18) загрузка из GitHub Releases
- ccache кэширование
- Автоматическое создание PKG через pkgTool

### Stub Headers (include/)
Созданы заглушки для PS4 SDK типов, отсутствующих в OpenOrbis:
- libScePad.h, orbisPad.h - типы OrbisPadConfig, ScePadData, функции scePadRead
- freetype-gl.h - векторные типы vec2/vec3/vec4, ivec2/ivec4
- orbisGl.h, orbisNfs.h, orbislink.h, libkernel.h, dialog.h, user_mem.h, и др.

## Процесс и ошибки (Process & Errors)

### Попытка 1-3: ps4dev/ps4sdk Docker образы
- Ошибка: Docker образы `ghcr.io/ps4dev/ps4sdk:latest` и `ps4dev/ps4sdk:latest` не найдены
- CMake сборка ps4sdk из исходников падала (ps4sdk использует make, не CMake)

### Попытка 4: OpenOrbis toolchain (текущий подход)
- Toolchain загружается из GitHub Releases OpenOrbis/OpenOrbis-PS4-Toolchain
- Структура toolchain: `linux/`, `macos/`, `windows/` поддиректории

### Текущие ошибки сборки (Build Errors)

#### Ошибка 1: sys/_types.h конфликт
```
include/defines.h:51:10: fatal error: sys/_types.h: No such file or directory
```
**Причина**: defines.h включал `<sys/_types.h>`, но OpenOrbis toolchain имеет свой собственный этот заголовок. Мой созданный stub конфликтовал с toolchain headers (__mbstate_t, fd_set typedefs).
**Исправление**: Убран `#include <sys/_types.h>` из defines.h (commit 9a696af)

#### Ошибка 2: Отсутствующие source файлы в Makefile
```
make: *** No rule to make target 'source/GLES2_common.o', needed by 'bin/homebrew.elf'. Stop.
```
**Причина**: Makefile перечислял `source/GLES2_common.cpp` и `source/GLES2_badges.cpp`, которых не существует в репозитории.
**Исправление**: Убраны из SourceFiles в Makefile (commit 9a696af)

#### Ошибка 3: Неправильный путь к toolchain в workflow
```
g++ ... (вместо orbis-clang++)
```
**Причина**: Workflow добавлял `${ORBISDEV}/bin` в PATH, но toolchain имеет структуру `${ORBISDEV}/linux/bin/`
**Исправление**: Изменено на `${ORBISDEV}/linux/bin` во всех трех jobs (build, lint, test-build) (commit 9a696af)

#### Ошибка 4: Template overload в sfo.hpp (исправлено ранее)
```
template specialization conflict: GetValueFor<std::string> vs GetValueFor<u64>
```
**Исправление**: Заменены explicit specializations на отдельные функции `GetValueForU64()` и `GetValueForString()`

#### Ошибка 5: GLuint не объявлен в utils.h (исправлено ранее)
```
void render_button(GLuint btn, ...)
```
**Исправление**: Добавлен `#include <GLES2/gl2.h>` и `#include <EGL/egl.h>` в utils.h

#### Ошибка 6: Отсутствующие типы pad/input в main.cpp (исправлено ранее)
```
OrbisPadConfig, ScePadData, scePadRead, atomic_bool
```
**Исправление**: Созданы libScePad.h и orbisPad.h stubs, добавлен include в main.cpp

## Где остановились (Current State)

Последний коммит: **35f2388** - "Fix PS5 UI compilation: add mat4 type and matrix functions, add ORBIS_CreateProgram wrapper"
- Запущена новая сборка GitHub Actions (автоматически после push)
- Исправлены: sys/_types.h include, отсутствующие source файлы, toolchain PATH
- **Исправление 1 (commit 5e6d2f8)**: Duplicate symbol errors при линковке
  - Проблема: ps5_ui.cpp включал .cpp файлы напрямую (`#include "GLES2_ps5_background.cpp"`), что вызывало дублирование символов при линковке
  - Решение: Созданы правильные заголовочные файлы (GLES2_ps5_background.h, GLES2_ps5_tiles.h), добавлены декларации функций в defines.h, изменены include в ps5_ui.cpp на заголовочные файлы
- **Исправление 2 (commit 759d05b)**: Workflow не ловил ошибки make из-за отсутствия `set -o pipefail`
  - Добавлен `set -o pipefail` в build, lint и test-build jobs
- **Исправление 3 (commit 347254a)**: Makefile использует неправильный путь к toolchain инструментам
  - `$(ORBISDEV)/bin/make_fself.py` и `$(ORBISDEV)/bin/pkgTool` изменены на `$(ORBISDEV)/linux/bin/...`
- **Исправление 4 (commit 35f2388)**: Отсутствующие mat4 тип и ORBIS_CreateProgram функция
  - Проблема: PS5 UI код (GLES2_ps5_background.cpp, GLES2_ps5_tiles.cpp, ps5_icons.cpp) использовал `mat4` тип и `mat4_ortho()` функцию, которых не было в кодовой базе. Также использовался `ORBIS_CreateProgram()` которого не существовало (только `BuildProgram()`).
  - Решение: Добавлены в GLES2_common.h:
    - `mat4` struct (4x4 float матрица)
    - C-style функции: `mat4_set_identity`, `mat4_set_orthographic`, `mat4_translate`, `mat4_multiply` (совместимость с оригинальным кодом)
    - C++-style функции: `mat4_ortho`, `mat4_identity`, `mat4_translate_new`, `mat4_mul` (для PS5 UI кода)
    - `ORBIS_CreateProgram` wrapper, вызывающий `BuildProgram` из shader_common.cpp
    - Forward declaration для `BuildProgram` для решения зависимости inline функции
- **Исправление 5 (commit 9b96294)**: GLuint не определён при forward declaration
  - Проблема: Forward declaration `BuildProgram` и inline `ORBIS_CreateProgram` были размещены ДО подключения `orbisGl.h` / `GLES2/gl2.h` (через defines.h), из-за чего компилятор не знал тип `GLuint`.
  - Решение: Перенесены forward declaration и wrapper в конец GLES2_common.h, после всех OpenGL инклудов.

## Следующие шаги (Next Steps)

1. **Дождаться завершения новой сборки** (после push 9b96294)
2. **Если сборка пройдет**: Проверить артефакты (ELF, SELF, PKG)
3. **Если будут новые ошибки**:
   - Проверить логи компиляции на undefined references (linker errors)
   - Возможно понадобятся дополнительные stub функции для PS4 SDK
   - Проверить линковку с PS4 системными библиотеками (-lScePad_stub и т.д.)
   - Проверить конфликт с -lfreetype-gl (stub vs toolchain library)
4. **После успешной сборки**: Протестировать на реальном PS4 / эмуляторе
5. **Опционально**: Добавить release workflow для автоматического создания релизов
6. **Известные runtime issues (не блокируют сборку)**:
   - Процедурные иконки не рендерятся (TODO в GLES2_PS5Tiles_Render)
   - Pill buttons и button prompts не интегрированы в рендеринг
   - Модальные окна поиска/настроек не рендерятся (заглушки)

## Архитектура решения

```
Itemzflow-PS5-Fork/
├── source/
│   ├── main.cpp                 # Entry point с PS5 UI loop
│   ├── GLES2_ps5_background.cpp # PS5-style dynamic background
│   ├── GLES2_ps5_tiles.cpp      # App strip, glass buttons, toasts
│   ├── ps5_icons.cpp            # 10 procedural icons
│   ├── ps5_ui.cpp               # UI state machine
│   └── ... (original sources)
├── shaders/
│   ├── ps5_background.vert/frag
│   ├── ps5_tile.vert/frag
│   ├── ps5_pill_button.vert/frag
│   ├── ps5_button_prompt.vert/frag
│   └── ps5_toast.vert/frag
├── include/
│   ├── *.h (stubs для PS4 SDK)
│   └── GLES2_common.h, defines.h, utils.h, etc.
├── .github/workflows/build.yml  # CI/CD pipeline
└── Makefile                     # OpenOrbis-compatible build
```

## Ключевые технические детали

- **Toolchain**: OpenOrbis v0.5.4 (LLVM 18) - cross-compiler для PS4 (orbis-clang++)
- **Graphics**: OpenGL ES 2.0 via orbisGl, GLSL ES 1.0 shaders
- **Math**: freetype-gl vector types (vec2/vec3/vec4, ivec2/ivec4)
- **PKG Creation**: pkgTool + make_fself.py с auth info
- **No asset pipeline**: Все иконки и UI элементы рендерятся процедурно через GLES2 primitives# Build trigger Wed Dec  9 11:39:13 MSK 2026

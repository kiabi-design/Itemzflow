# Itemzflow PS5 Fork

A PS5-style UI redesign for [Itemzflow](https://github.com/LightningMods/Itemzflow) - a homebrew home menu replacement for jailbroken PlayStation 4 consoles.

## 🎮 Design Inspiration

This fork completely redesigns the Itemzflow UI to match the **PlayStation 5 Home Menu** aesthetic:

- **Dynamic Midnight Blue Background** - Animated radial gradients, wave rings, and floating bokeh particles
- **Horizontal App Strip** - PS5-style tile row with smooth scale/selection animations
- **Hero Section** - Selected app details with title, Title ID, Play button, Options, and description
- **Glass Morphism Buttons** - Frosted glass "pill" buttons with hover/active states
- **DualSense Button Prompts** - Bottom bar with Cross, Triangle, Circle, Options glyphs
- **Toast Notifications** - Slide-in notifications from top-right
- **Search & Settings Modals** - Glass panels with backdrop blur

## 📁 Project Structure

```
Itemzflow-PS5-Fork/
├── .github/
│   ├── workflows/
│   │   └── build.yml           # GitHub Actions CI/CD pipeline
│   └── actions/
│       └── setup-ps4sdk/       # Custom action to install PS4 SDK
├── include/
│   ├── defines.h               # Original Itemzflow defines
│   ├── GLES2_common.h          # Original GLES2 common
│   ├── ps5_icons.h             # PS5-style procedural icon definitions
│   ├── ps5_ui.h                # PS5 UI system main header
│   └── ... (other original headers)
├── source/
│   ├── GLES2_ps5_background.cpp    # Dynamic PS5 background renderer
│   ├── GLES2_ps5_tiles.cpp         # Tile, button, prompt, toast renderers
│   ├── ps5_icons.cpp               # Procedural icon implementations
│   ├── ps5_ui.cpp                  # PS5 UI state machine & integration
│   ├── main.cpp                    # Modified entry point (see below)
│   └── ... (other original source files)
├── shaders/
│   ├── ps5_background.vert/frag    # Background shaders (GLSL)
│   ├── ps5_tile.vert/frag          # Tile shaders
│   ├── ps5_pill_button.vert/frag   # Glass button shaders
│   ├── ps5_button_prompt.vert/frag # DualSense prompt shaders
│   └── ps5_toast.vert/frag         # Toast notification shaders
├── assets/                       # Original assets (buttons, fonts, images)
├── App-Media-Assets/             # PKG build assets
└── Makefile                      # Modified to include new PS5 sources
```

## 🚀 Building

### Prerequisites

- **PS4 SDK (ORBISDEV)** - Required for compilation
- **orbis-clang/orbis-clang++** - PS4 cross-compiler toolchain
- **pkgTool** - For PKG creation
- **make_fself.py** - For SELF creation

### Local Build

```bash
# Set up ORBISDEV environment
export ORBISDEV=/path/to/your/orbisdev
export PATH=$ORBISDEV/bin:$PATH

# Build
cd itemzflow
make -j$(nproc)

# Create PKG
make pkg_build
```

### GitHub Actions Build

The repository includes a complete CI/CD pipeline that:

1. **Installs PS4 SDK** automatically using a custom action
2. **Builds** the ELF, SELF, and PKG files
3. **Runs code quality checks** (clang-tidy)
4. **Tests multiple configurations** (Debug/Release)
5. **Uploads artifacts** for every build
6. **Publishes to GitHub Releases** on tag push

Trigger a build by:
- Pushing to `main`/`master`
- Creating a Pull Request
- Manually running the workflow
- Creating a GitHub Release

## 🔧 Integration Guide

### Modifying main.cpp

Replace the existing render loop with the PS5 UI system:

```cpp
// In main.cpp - replace the old render loop
#include "ps5_ui.h"

int main() {
    // ... existing initialization ...
    
    // Initialize PS5 UI
    PS5UI_Init(width, height);
    
    // Main loop
    while (running) {
        double deltaTime = getDeltaTime();
        
        // Handle input
        ScePadData pad;
        scePadRead(0, &pad, 1);
        PS5UI_HandleInput(pad.buttons, true);
        PS5UI_HandleAnalog(pad.lx, pad.ly);
        
        // Render PS5 UI instead of old GLES2 render functions
        PS5UI_Render(width, height, deltaTime);
        
        // Swap buffers
        eglSwapBuffers(display, surface);
    }
    
    PS5UI_Fini();
    return 0;
}
```

### Adding Custom Apps

Edit `source/ps5_ui.cpp` and add to `s_defaultApps` array:

```cpp
static const PS5AppData s_defaultApps[] = {
    // ... existing apps ...
    {
        "MYAP00001", "My Homebrew App", "Welcome to My App",
        "Description of my awesome homebrew application.",
        {0.5f, 0.2f, 0.8f},  // Accent color (purple)
        {0.6f, 0.3f, 0.9f},  // Glow color
        false,               // Is utility (shows "Open" instead of "Play Game")
        ICON_GAME_LIBRARY    // Or add new icon type to ps5_icons.h
    }
};
```

### Custom Icons

Add new icon types in `include/ps5_icons.h` and implement in `source/ps5_icons.cpp`:

```cpp
// In ps5_icons.h - add to enum
enum PS5IconType {
    // ... existing ...
    ICON_MY_CUSTOM_APP,
    ICON_COUNT
};

// In ps5_icons.cpp - add DrawMyCustomApp function
namespace PS5IconsInternal {
    void DrawMyCustomApp(const vec4& rect, const vec3& accent, bool selected, float time) {
        // Draw using helper primitives:
        // DrawCircle, DrawLine, DrawRoundedRect, DrawTriangle, etc.
    }
}
```

## 🎨 PS5 UI Features

### Background Shader (`GLES2_ps5_background.cpp`)
- Layered radial gradients (blue + gold)
- Animated wave rings (PS5 signature)
- 12 floating bokeh particles with organic motion
- Vignette for text legibility
- Film grain effect
- Gamma-corrected output

### Tile System (`GLES2_ps5_tiles.cpp`)
- **Selected tile**: 1.35x scale, white border, pulsing blue glow
- **Hovered tile**: 1.05x scale, white border, accent glow
- **Inactive tile**: Subtle border only
- Smooth scale interpolation (0.15 lerp factor)
- Procedural icons via `ps5_icons.cpp`

### Glass Pill Buttons
- Frosted glass background (`rgba(255,255,255,0.16)`)
- Backdrop blur simulation
- Hover: brighter glass, white border, outer glow
- Active: pressed scale (0.98x), darker glass
- Top highlight for glass effect

### DualSense Button Prompts
- White circular background
- Dark blue glyphs (#071636)
- Hover: scale 1.1x, bright white background
- Supports custom glyph textures

### Toast Notifications
- Slide-in from top-right (cubic easing)
- Glass background with left accent bar
- Auto-dismiss after 3 seconds
- Shine sweep animation

## 📦 GitHub Actions Details

The workflow (`.github/workflows/build.yml`) includes:

| Job | Purpose |
|-----|---------|
| `build` | Main build - compiles ELF/SELF/PKG, uploads artifacts |
| `lint` | Code quality - runs clang-tidy on source files |
| `test-build` | Matrix build - tests Debug and Release configs |

The custom action (`.github/actions/setup-ps4sdk/`) handles:
- Caching ORBISDEV installation (~2GB)
- Installing build dependencies
- Configuring ccache for cross-compilation
- Setting up environment variables

## 🔄 Migration from Original Itemzflow

### Files to Replace/Modify:
1. **main.cpp** - Replace render loop with `PS5UI_Render()`
2. **Makefile** - Add new source files:
   ```makefile
   SourceFiles += source/GLES2_ps5_background.cpp
   SourceFiles += source/GLES2_ps5_tiles.cpp
   SourceFiles += source/ps5_icons.cpp
   SourceFiles += source/ps5_ui.cpp
   ```
3. **defines.h** - Add PS5 UI constants if needed

### Files to Remove/Disable:
- Old menu rendering (`GLES2_menu.cpp` render calls)
- Old coverflow rendering (if not needed)
- Old background rendering

## 📝 License

Same as original Itemzflow - see [LICENSE](../LICENSE)

## 🙏 Credits

- **Original Itemzflow** by [LightningMods](https://github.com/LightningMods)
- **PS5 UI Design** inspired by Sony PlayStation 5 Home Menu
- **Procedural Icons** custom implementation matching PS5 aesthetic
- **Shaders** written in GLSL ES 1.0 for OpenGL ES 2.0 compatibility

---

**Built with ❤️ for the PS4 homebrew community**
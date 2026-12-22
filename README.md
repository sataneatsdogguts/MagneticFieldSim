# MagneticFieldSim

A C++ application for numerical simulation and 3D visualization of a charged particle moving in a magnetic field.

The project was developed as university semester project. It combines classical mechanics, numerical integration methods, and real-time 3D visualization using OpenGL.

## Features

- Simulation of charged particle motion in a magnetic field.
- Numerical integration using the fourth-order Runge–Kutta method (RK4).
- Analytical solution for a particle's coordinates in constant and hyperbolic magnetic field.
- 3D visualization of the particle and its trajectory.
- Camera control and interactive visualization.
- Configurable physical parameters of the simulation.

<img width="625" height="432" alt="image" src="https://github.com/user-attachments/assets/370d96e7-5279-41be-bcde-12d257e6550a" />
<img width="625" height="432" alt="image" src="https://github.com/user-attachments/assets/d7552008-fcf4-4c35-90f2-dce970f1699d" />
<img width="625" height="425" alt="image" src="https://github.com/user-attachments/assets/e1fa50bf-6acd-4e46-a401-5996cd332d9b" />

## Technologies

- **C++** — application logic and physics calculations.
- **OpenGL** — 3D visualization.
- **GLFW** — window and input management.
- **GLAD** — OpenGL function loading.
- **GLM** — mathematical operations.
- **Dear ImGui** — user interface.

## Documentation

The project report contains a description of the physical model, mathematical calculations, implementation details, and simulation results.

[Read the project report](docs/report.pdf)

## Build

### Requirements

- CMake 3.14 or newer
- C++17 compatible compiler
- OpenGL
- GLFW 3.3+
- GLM

GLAD and Dear ImGui are included in the repository.

### Linux

Install dependencies (Arch Linux / CachyOS):

```bash
sudo pacman -S cmake glfw glm
```

Configure and build:

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

Run:

```bash
./build/MagneticFieldSimulation
```

### Windows

Requirements:

- Visual Studio 2022 with Desktop development with C++
- CMake
- vcpkg

Install dependencies using vcpkg:

```powershell
vcpkg install glfw3 glm
```

Configure the project:

```powershell
cmake -S . -B build `
  -G "Visual Studio 17 2022" `
  -A x64 `
  -DCMAKE_TOOLCHAIN_FILE="C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

Build:

```powershell
cmake --build build --config Release
```

Run:

```powershell
.\build\Release\MagneticFieldSimulation.exe
```

---

Thanks for stopping by! :)

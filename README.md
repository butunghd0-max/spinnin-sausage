# Spinning Sausage - ASCII 3D Ellipsoid Renderer

A terminal-based 3D rotating sausage (ellipsoid) rendered in colored ASCII characters, written in C++. Not a donut, but my sausage.

---

## How It Works

### The Shape: Parametric Ellipsoid

Instead of sweeping a circle around an empty center (torus), this program traces the surface of an **ellipsoid**, a sphere stretched along one axis.

Two angles sweep the surface:

- **theta** (`j`, from -pi/2 to pi/2), pole to pole
- **phi** (`i`, from 0 to 2pi), around the equator

The parametric equations are:

```
x = L * cos(theta) * cos(phi)
y = R * cos(theta) * sin(phi)
z = R * sin(theta)
```

Where `L` (length) and `R` (radius) control the shape's proportions. With `L = 3` and `R = 1.5`, you get a shape that is longer than it is thick, a sausage.

### The Engine

| Component                                | What It Does                                                                                                                                                                                                              |
| ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Frame Buffer** (`char b[1760]`)        | An 80x22 character grid. Cleared to spaces each frame, then filled with ASCII shading characters.                                                                                                                         |
| **Z-Buffer** (`float z[1760]`)           | Tracks the depth of every rendered pixel. Only the closest surface point gets drawn, so the front of the sausage hides the back.                                                                                          |
| **Color Buffers** (`int cr/cg/cb[1760]`) | Stores per-pixel RGB color values. Mapped from a 4-stop brown-to-golden gradient based on surface lighting.                                                                                                               |
| **Rotation Matrices**                    | Two rotation angles (`A` and `B`) spin the shape around the X and Z axes each frame. Standard 3x3 rotation matrix math.                                                                                                   |
| **Perspective Projection**               | Divides by `z_depth` to simulate depth. Farther points appear smaller, closer points appear larger.                                                                                                                       |
| **Dual Light Shader**                    | A key light from the upper-left-front and a warm rim light from behind. Computes a surface normal per point, dot-products it against both light vectors, and maps the result to both an ASCII character and an RGB color. |

### Shape Variants

Change the `L` and `R` values in the code to morph the shape:

| `L`    | `R`   | Result                       |
| ------ | ----- | ---------------------------- |
| `3.0`  | `1.5` | **Sausage** (default)        |
| `1.0`  | `3.0` | **Coin** (short and wide)    |
| `10.0` | `0.2` | **Needle** (extremely thin)  |
| `2.0`  | `2.0` | **Sphere** (perfectly round) |

### Color Rendering

The sausage uses ANSI 24-bit true color escape codes (`\x1b[38;2;R;G;Bm`) to paint each character. The color is determined by a 4-stop gradient based on how much light hits each surface point:

| Zone        | Color               | RGB Range                         |
| ----------- | ------------------- | --------------------------------- |
| Deep shadow | Very dark brown     | (35, 10, 5) to (95, 28, 13)       |
| Shadow      | Dark reddish-brown  | (95, 28, 13) to (170, 68, 28)     |
| Mid         | Warm brown-orange   | (170, 68, 28) to (225, 128, 53)   |
| Highlight   | Golden sausage skin | (225, 128, 53) to (255, 208, 143) |

A secondary rim light adds a subtle orange edge glow so the sausage does not disappear into the background.

---

## IB Math AA HL Connections

This project directly implements several topics from the IB Mathematics: Analysis and Approaches Higher Level syllabus:

| Syllabus Topic | Concept                                | Where It Appears                                                                |
| -------------- | -------------------------------------- | ------------------------------------------------------------------------------- |
| **3.4**        | The unit circle, sine, and cosine      | `sin()` and `cos()` calls that generate every point on the ellipsoid surface    |
| **3.6**        | Trigonometric identities and equations | The parametric ellipsoid equations are built entirely from trig functions       |
| **3.7**        | Composite trig functions               | Rotation applies `sin(A+B)`-style transformations via matrix multiplication     |
| **3.12**       | Vector operations and dot product      | The lighting shader computes `normal * light_direction` to determine brightness |
| **3.13**       | Scalar and vector products             | Surface normals are computed per-point and transformed alongside geometry       |

---

## Build and Run

### Prerequisites

- **g++** (MinGW-W64 or equivalent), any C++11-compatible compiler
- A terminal that supports ANSI escape codes (Windows Terminal, most Linux/macOS terminals)

### Compile and Execute

```bash
g++ -O2 sausage.cpp -o sausage.exe
./sausage.exe
```

Or in VS Code: press **Ctrl+Shift+B** to build, then run `./sausage.exe` in the integrated terminal.

Press **Ctrl+C** to stop.

---

## Project Structure

```
spinning sausage cpp/
├── .vscode/
│   ├── c_cpp_properties.json   # IntelliSense config
│   ├── launch.json             # Debug config (F5)
│   ├── settings.json           # Code Runner config
│   └── tasks.json              # Build task (Ctrl+Shift+B)
├── sausage.cpp                 # Main source file
└── README.md                   # This file
```

---

## References

- **Andy Sloane's Spinning Donut**: The original `donut.c` that inspired this project. [a1k0n.net/2011/07/20/donut-math.html](https://a1k0n.net/2011/07/20/donut-math.html)
- **Ellipsoid Parametric Equations**: Standard parametric surface definition from multivariable calculus.
- **Rotation Matrices**: Euler rotation matrices for 3D transformations.

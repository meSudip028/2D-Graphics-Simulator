# 2D Graphics Drawing & Transformation Simulator
### Computer Graphics College Project
### Language: C++ with OpenGL (GLUT / freeglut)

---

## What This Project Does

This program implements fundamental Computer Graphics algorithms:

| Feature          | Algorithm Used              |
|------------------|-----------------------------|
| Draw Line        | DDA (Digital Differential Analyzer) |
| Draw Circle      | Midpoint Circle Algorithm   |
| Translation      | Matrix Translation          |
| Rotation         | Matrix Rotation (around centroid) |
| Scaling          | Matrix Scaling (around centroid) |

---

## Files Included

```
graphics_project/
├── main.cpp        ← All source code (single file)
├── README.md       ← This file
└── Makefile        ← Build script (Linux/Mac)
```

---

## HOW TO INSTALL & RUN

---

### ✅ Option 1: Windows (Easiest)

**Step 1 — Install freeglut**
- Download freeglut from: https://www.transmissionzero.co.uk/software/freeglut-devel/
- Or use MinGW/MSYS2 and run:
  ```
  pacman -S mingw-w64-x86_64-freeglut
  ```

**Step 2 — Compile using MinGW (Command Prompt)**
```
g++ main.cpp -o graphics -lfreeglut -lopengl32 -lglu32
```

**Step 3 — Run**
```
graphics.exe
```

---

### ✅ Option 2: Linux (Ubuntu/Debian)

**Step 1 — Install dependencies**
```bash
sudo apt-get install freeglut3-dev libgl1-mesa-dev libglu1-mesa-dev
```

**Step 2 — Compile**
```bash
g++ main.cpp -o graphics -lGL -lGLU -lglut
```

**Step 3 — Run**
```bash
./graphics
```

---

### ✅ Option 3: Linux using Makefile
```bash
make
./graphics
```

---

### ✅ Option 4: Mac (using Homebrew)

**Step 1 — Install freeglut**
```bash
brew install freeglut
```

**Step 2 — Compile**
```bash
g++ main.cpp -o graphics -framework OpenGL -framework GLUT
```

---

## HOW TO USE THE PROGRAM

### Drawing
| Key / Action            | What it does                        |
|-------------------------|-------------------------------------|
| Press `L`               | Switch to Line drawing mode (DDA)   |
| Press `C`               | Switch to Circle drawing mode       |
| Click once on canvas    | Set start point / circle center     |
| Click again on canvas   | Set end point / radius edge         |

### Transformations
| Key   | What it does                     |
|-------|----------------------------------|
| `T`   | Apply Translation to all shapes  |
| `R`   | Apply Rotation to all shapes     |
| `S`   | Apply Scaling to all shapes      |

### Adjust Transform Parameters
| Key        | Effect                        |
|------------|-------------------------------|
| `+` / `-`  | Increase / decrease tx        |
| `9` / `0`  | Increase / decrease ty        |
| `[` / `]`  | Decrease / increase angle     |
| `1` / `2`  | Decrease / increase scale X   |
| `3` / `4`  | Decrease / increase scale Y   |

### Other
| Key   | What it does         |
|-------|----------------------|
| `U`   | Undo last shape      |
| `X`   | Clear all shapes     |
| `ESC` | Exit program         |

---

## Algorithm Explanations (for Viva)

### DDA Line Algorithm
```
dx = x2 - x1
dy = y2 - y1
steps = max(|dx|, |dy|)
xi = dx / steps
yi = dy / steps
Plot (x, y) then x += xi, y += yi for each step
```

### Midpoint Circle Algorithm
```
x = 0, y = r
p = 1 - r  (decision parameter)
while x < y:
    x++
    if p < 0:  p = p + 2x + 1
    else:      y--; p = p + 2(x-y) + 1
    Plot 8 symmetric points
```

### Translation Matrix
```
x' = x + tx
y' = y + ty
```

### Rotation Matrix (around pivot cx, cy)
```
x' = cx + (x-cx)*cos(θ) - (y-cy)*sin(θ)
y' = cy + (x-cx)*sin(θ) + (y-cy)*cos(θ)
```

### Scaling Matrix (around pivot cx, cy)
```
x' = cx + (x-cx)*sx
y' = cy + (y-cy)*sy
```

---

## Project Title (Use any of these)
- 2D Graphics Drawing Simulator
- Computer Graphics Transformation Tool
- Basic Graphics Editor using OpenGL
- Graphics Algorithms Visualizer

---

## Made with: C++ | OpenGL | GLUT/freeglut

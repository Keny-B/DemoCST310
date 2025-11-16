# Project 8 – Simple Demo Scene: Nonlinear Lissajous Galaxy

**Course:** CST-310 Computer Graphics  
**Instructor:** Ricardo Citro  
**Student:** Keny Beauzile  
**Due date:** November 16, 2025  

This project implements a 3D demo scene in C++ and OpenGL with **fewer than 100 lines
of C++/OpenGL code**. The scene shows a colorful, animated galaxy made of points that
lie on a **nonlinear Lissajous-style torus surface**. The entire galaxy slowly rotates
in 3D, creating depth through motion and perspective.

---

## 1. Overview of the demo scene

- The scene is a **3D point cloud** forming a twisted ring (torus) that “breathes” and
  ripples over time.
- Each point follows a position defined by trigonometric functions of two parameters
  `u` and `v` plus time `t`.
- Colors vary smoothly over the surface, giving a rainbow “demo scene” style look.
- A simple orbiting camera (rotation of the model) emphasizes the 3D structure.

---

## 2. Mathematical model (nonlinear functions)

We model the galaxy as a parametric surface with parameters

- `u ∈ [0, 2π)` (angle around the main ring)
- `v ∈ [0, 2π)` (angle inside the ring cross-section)
- `t` = time, from `glfwGetTime()`.

Two **nonlinear radii** are defined:

- **Major radius (ring size)**  
  \[
  R(u,t) = 1.0 + 0.3 \sin(2u + 0.5 \sin t)
  \]
- **Minor radius (tube thickness)**  
  \[
  r(v,t) = 0.25 + 0.1 \sin(3v + t)
  \]

Then we define the 3D position (a torus with extra wobble in `y`):

\[
\begin{aligned}
\theta(u,t) &= u + 0.3 \sin t \\
x &= (R + r \cos(v+t)) \cos\theta \\
y &= 0.3 \sin(2u - t) + r \sin(v+t) \\
z &= (R + r \cos(v+t)) \sin\theta
\end{aligned}
\]

All three coordinates depend **nonlinearly** on `u`, `v` and `t` (nested sines, mixed
frequencies). This produces the complex, quasi-chaotic motion that makes the scene
interesting to watch.

Colors are also computed from trigonometric functions:

\[
\begin{aligned}
c_r &= 0.5 + 0.5 \sin(u + v + t) \\
c_g &= 0.5 + 0.5 \sin(0.5u - 1.5t) \\
c_b &= 0.5 + 0.5 \cos(2v + t)
\end{aligned}
\]

giving a smooth RGB gradient across the galaxy.

---

## 3. Programming and OpenGL concepts

Key concepts used:

- **GLFW** for creating the window, OpenGL context, and handling input.
- **Legacy/compatibility OpenGL** (GL 2.1 style) to keep the code extremely short:
  - `glMatrixMode`, `glOrtho`, `glTranslatef`, `glRotatef` for camera and model transform.
  - `glBegin(GL_POINTS)…glEnd()` to stream points procedurally every frame.
  - `glEnable(GL_DEPTH_TEST)` and a depth buffer for proper 3D ordering.
- The whole scene is **procedural**: no VBOs or meshes stored in memory. Every frame,
  the CPU loops over `(u, v)` samples and recomputes positions using the formulas
  above.

This satisfies the “procedural methods” & “nonlinear mathematical function” spirit of
Project 8 while respecting the 100-line limit.

---

## 4. Algorithm (high-level steps)

1. Initialize GLFW and create an 800×600 window and OpenGL context.
2. Enable depth testing and set a dark blue clear color.
3. In the render loop:
   1. Read the current time `t`.
   2. Update the viewport and set an orthographic projection with `glOrtho`.
   3. Initialize the model-view matrix, translate the scene backward, and apply a
      slow rotation based on `t`.
   4. Clear color and depth buffers.
   5. Begin drawing `GL_POINTS`.
   6. For each `(i, j)` sample:
      - Convert to parameters `u`, `v`.
      - Compute `R(u,t)` and `r(v,t)`.
      - Compute `(x, y, z)` using the parametric equations.
      - Compute RGB color from `(u, v, t)`.
      - Send the vertex and color with `glColor3f` and `glVertex3f`.
   7. End the point batch, swap buffers, and process input.
   8. If ESC is pressed, close the window.
4. Terminate GLFW and exit.

You can draw a flowchart from this sequence (Initialization → Per-frame update →
Nested loops over `u, v` → Draw points → Swap buffers).

---

## 5. Build & run

See **`run.txt`** for full commands. Short version:

```bash
sudo apt install -y build-essential libglfw3-dev mesa-common-dev
g++ -std=c++17 -O2 main.cpp -o project8_demo $(pkg-config --cflags --libs glfw3)
./project8_demo

# CS-330-14891-M01-Comp-Graphic-and-Visualization
CS-330-14891-M01 Comp Graphic and Visualization
CS 330 – Final Project (OpenGL)

A lightweight 3D workstation scene built in C++ and OpenGL for SNHU CS-330.
The scene recreates a desktop monitor on a wooden surface with matching side panels, a keyboard in front, and a mouse to the right—implemented using low-poly primitives, Phong lighting, textures, and interactive camera controls.

Features

Low-poly primitives: plane (desk), boxes (monitor, base, panels, keyboard), cylinder (stand, scroll wheel)

Texturing: rustic wood (desk), stainless/metal (monitor + side panels)

Lighting: 2 lights using full Phong model (ambient, diffuse, specular)

Camera: free-look + speed control; perspective / orthographic toggle

Rubric targets: ≥4 objects, ≥2 textured objects, ≥2 light sources (incl. one colored), proper placement, interactivity

Controls

W / A / S / D – move forward / left / back / right

Q / E – move down / up

Mouse – look around (pitch / yaw)

Mouse wheel – adjust camera travel speed

P / O – toggle Perspective / Orthographic projection

Build & Run (Windows + Visual Studio)

Clone the repo.

Open 7-1_FinalProjectMilestones.sln in Visual Studio 2019/2022.

Ensure x64 and Debug (or Release) are selected.

Build and run the CS-330 OpenGL 3D Scene project.

The course starter includes required deps (GLFW/GLM/stb_image) pre-wired. No extra setup should be needed.

Assets

This project expects the textures at:

Utilities/textures/rusticwood.jpg
Utilities/textures/stainless.jpg


If textures don’t appear, verify the relative paths above match your local layout.

Repo Structure
/ (root)
├─ MainCode.cpp
├─ SceneManager.h / SceneManager.cpp
├─ ViewManager.h / ViewManager.cpp
├─ vertexShader.glsl
├─ fragmentShader.glsl
├─ 7-1_FinalProjectMilestones.sln
└─ Utilities/
   └─ textures/
      ├─ rusticwood.jpg
      └─ stainless.jpg

Implementation Notes

Geometry: kept well under 1,000 triangles per object by relying on boxes/planes/cylinders.

Texturing strategy: monitor & side panels render texture-only (lighting disabled) for a crisp, UI-like look; desk uses lighting for depth/realism.

Lighting setup: neutral key light + warm fill; low ambient strength to avoid wash-out.

Transforms: all objects placed via explicit scale/rotate/translate; keyboard/mouse pitched slightly for a natural view.

Grading Checklist (Quick Map)

✅ 3D Objects: monitor (box), stand (cylinder), base (box), desk (plane), side panels (boxes), keyboard (boxes), mouse (box + cylinder)

✅ Textures: wood on desk; stainless on monitor + side panels (≥1024×1024)

✅ Lighting: 2 lights (key + warm fill) with ambient/diffuse/specular

✅ Placement: matched 2D reference layout with correct relative positions

✅ Navigation: WASD/QE + mouse look + scroll speed

✅ Projection: P/O toggle for perspective/orthographic

✅ Best Practices: modular helpers, concise comments, readable formatting

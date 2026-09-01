# SVG to PNG Converter

A C++ vector graphics parser and rasterizer developed for the **Programação** (Programming) course at the **Faculty of Engineering, University of Porto (FEUP)**.

The application reads SVG files in XML format, processes geometric primitives and 2D coordinate transformations, and renders the result as a PNG image.

## Supported SVG Elements & Features

- **Geometric Primitives**: `<rect>`, `<circle>`, `<ellipse>`, `<line>`, `<polyline>`, `<polygon>`
- **Grouping & Element Reuse**: `<g>` container groups and `<use href="#id">` element cloning
- **Transformations**: `translate`, `rotate`, `scale`, and `transform-origin`
- **Libraries**: `tinyxml2` for XML parsing and `stb_image_write` for PNG rasterization

---

## How to Build and Run

### Prerequisites

- A C++ compiler (`g++`) with C++11 support
- `make`

### 1. Build the Project

From the project root directory, run:

```bash
make
```

This compiles the source files and generates three executables in the root directory:
- `svgtopng` - Main SVG to PNG converter
- `test` - Automated test suite runner
- `xmldump` - Debug tool that prints the parsed XML element tree

### 2. Convert an SVG to PNG

To convert an SVG file to PNG, pass the input SVG file path and the desired output PNG file path to `svgtopng`:

```bash
./svgtopng input/batman.svg output/batman.png
```

You can test with any SVG file inside the `input/` folder, for example:

```bash
./svgtopng input/lion.svg output/lion.png
./svgtopng input/rotate_polygon.svg output/rotate_polygon.png
```

### 3. Run the Test Suite

To run all automated conversion tests against reference images in `expected/`:

```bash
./test
```

This will run every test in `input/`, save the generated images in `output/`, compare them pixel-by-pixel against `expected/`, and output a test pass/fail summary.

### 4. Clean Build Files

To remove compiled `.o` files, static libraries, and executables:

```bash
make clean
```

---

## Project Structure

- `SVGElements.hpp` / `SVGElements.cpp` – Polymorphic `SVGElement` base class and shape implementations (`Ellipse`, `Circle`, `Polyline`, `Line`, `Polygon`, `Rectangle`).
- `readSVG.cpp` – Recursive XML parser that constructs the shape vector and handles transforms/grouping.
- `PNGImage.hpp` / `PNGImage.cpp` – Pixel buffer wrapper for raster graphics and PNG output.
- `Color.hpp` / `Point.hpp` – RGB color handling and 2D coordinate representation.
- `svgtopng.cpp` – Main command-line program.
- `test.cpp` – Automated test driver.
- `xmldump.cpp` – XML structure dump tool.

---

## Authors

- **Catarina Loureiro de Bastos**
- **Nuno Filipe Nunes Costa**
- **Vasco Miguel Fidalgo Martins Gonçalves**

*Faculty of Engineering, University of Porto (FEUP)*

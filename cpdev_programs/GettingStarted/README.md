# Getting Started

Variables, IF/ELSE and a FOR loop.

## Open and build

Open **this project folder** in VS Code, trust it, and run **CPDev: Build Project** or press **Ctrl+Shift+B**. The project selects the bundled internal STComp10 compiler and VM configuration; a separate CPDev installation is not required. Outputs are written under `build/`.

## Try in the editor

Open `POU/Main.cst`, hover over `Counter`, and use Ctrl+Space to inspect completion. Use Outline to navigate the variable section. Change the loop bound and rebuild. The enabled branch adds the numbers 1 through 5, so `Total` becomes 15.

These are editor/compiler examples. Building generates `.xcp` and `.dcp`; executing a program requires a compatible runtime or simulator and the appropriate I/O setup.

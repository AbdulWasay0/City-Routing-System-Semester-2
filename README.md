# City Routing System

A C++ desktop visualization of Dijkstra’s shortest-path algorithm. Enter two cities to see how a route through an intermediate stop can beat a direct connection.

**C++ · SFML 2.5.1 · Weighted graphs · Semester 2**

## Try a route

Enter `Islamabad` as the source and `Lahore` as the destination, pressing Enter after each name. The graph contains ten weighted connections between Islamabad, Lahore, Pindi, Chakwal and Gujranwala.

| Candidate route | Distance in the model |
| --- | ---: |
| Islamabad → Lahore | 380 km |
| Islamabad → Gujranwala → Lahore | 218 + 83 = **301 km** |

The second route saves 79 km using the project's sample distances. At the retry prompt, press `2` to start again or `1` to exit.

## Build on Windows

1. Install Visual Studio with Desktop development with C++ and an x64 build of SFML 2.5.1 compatible with your compiler.
2. Open the [Visual Studio solution](City%20Routing%20System/SFML%20Routing%20System.sln) and select **Debug | x64**.
3. Under Project Properties, replace the local SFML paths in **C/C++ → Additional Include Directories** and **Linker → Additional Library Directories** with your installation's `include` and `lib` folders. The configuration uses `SFML_STATIC` and static debug libraries.
4. Run with `City Routing System` as the working directory so SFML can load `background.jpg`, `placeholder.png` and the supplied font.

## Inside the implementation

[Routing System.cpp](City%20Routing%20System/Routing%20System.cpp) stores connections in adjacency lists. `Dijkstra_Algorithm` updates distances and records each city's predecessor. `reconstructPath` follows those predecessors to build the final route. The display keeps the city sprites and labels in a linked list.

[Project report](Project_Report_City_Routing_System.pdf) · [Original setup notes](Read%20Me%20.docx)

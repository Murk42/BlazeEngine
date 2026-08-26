# Blaze Engine
Blaze Engine represents a C++ framework made to help me better understand software engineering. As time went on it became a more serious project. Its aim is to have everything in one place, with a clear interface and to ease general C++ application development (I use it for my side projects). It includes frequently used data structures, image manipulation functionalities, threading classes, logging system, file manipulation, window management, thin generalized graphics layer, OpenGL wrapper, UI, etc.

## High level overview

Blaze Engine is written in C++20. It's divided into 4 libraries: BlazeEngineCore, BlazeEngineRuntime, BlazeEngineGraphics and BlazeEngineUI. Each library depending on the previous ones. BlazeEngineCore is standalone - it doesn't need any third party dependencies, while that isn't true for the other 3 libraries.

### BlazeEngineCore
###### Dependencies: none
It defines and implements the basic types, data structures, helper methods. Some examples include:
- Math classes (general constexpr math functions, matrix, vectors, quaternions, 2d shape collision and manipulation)
- String classes (generic string template classes with manipulation functions and full UTF-8/UTF-16/UTF-32 support, string view)
- Containers (Array, List, Map, Set, Stack, Queue, View, Span, all with their custom iterators)
- Formatting (custom string formatting implementation, using the exact same syntax as the fmt library)
- Logging (logging to files, to the console, filtering logs, etc.)
- Event system (groundwork for an event system)
  
### BlazeEngineRuntime 
###### Dependencies: BlazeEngineCore, SDL3, sail
Meant to manage high level OS concepts like windows and input. It has a general application architecture API meant to help with modular and flexible application development. Some implemented functionalities include:
- Window manipulation (window creation and manipulation, multi-window support)
- Input handling
- Application framework (helper classes that help divide the application into different threads and layers)  

### BlazeEngineGraphics
###### Dependencies: BlazeEngineRuntime, glew
Implements generic graphics classes and systems. Some examples include:
- OpenGL C++ wrapper
- Graphics context (class that encapsulates a Graphics API context, doesn't have to be OpenGL)
- Common primitive rendering (Image, simple 3D mesh, etc...)
### BlazeEngineUI
###### Dependencies: BlazeEngineGraphics, freetype, harfbuzz
Highly extensible and efficient UI. Some implemented UI elements include: Label, Panel, Image, Button, TextField, Slider.

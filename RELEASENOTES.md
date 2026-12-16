## 0.2.0









* document `+lastWindowError`, returning a thread-local snapshot (code, frame, style mask, graphics hints, title, description) of the last failed window creation on the calling thread
* document ``-os_presentRGBABytes:size:`,` which presents a CPU-rendered RGBA frame directly to the native X11/Wayland window and makes the next ``os_swapBuffers`` skip `glfwSwapBuffers`
* document `GLFWGraphicsHintsOSMesa` for offscreen software OpenGL (GL 3.2 core), intended with ``MULLE_GLFW_PLATFORM=null`` for display-less applications
* add a "Add MulleGLFW as a cmake subproject" section to the README using FetchContent


feature: add Wayland desktop integration to GLFWOSWindow

* set the Wayland app id from the executable name, so GNOME Shell and docks can match a window to its .desktop file (icon, association, pinning)
* honor the `XDG_ACTIVATION_TOKEN` launch token via xdg-activation-v1, so a window launched from the app grid receives keyboard focus and the launcher's startup indicator ends
* fix `_windowCloseCallback` delivering UIWindowRefreshEvent instead of UIWindowCloseEvent



* new test covers creation attempts with 0x0, 0x128, and 128x0 frames
* asserts lastWindowError reports the error code, frame, style mask, and title for rejected windows


feature: add OSMesa off-screen rendering and window error reporting

* add GLFWGraphicsHintsOSMesa for display-less OpenGL 3.2 core rendering via OSMesa
* add +[GLFWOSWindow lastWindowError] exposing the error that caused the most recent window creation to fail
* add `-os_presentRGBABytes:size:` to present CPU-rendered RGBA frames directly to native X11/Wayland windows, bypassing the GL backbuffer
* add `-os_cancelClose` to cancel a pending window close request
* resolve GL entry points through GLFW instead of libGL, so OSMesa contexts are reachable
* honor `MULLE_GLFW_PLATFORM=null` to select GLFW's headless platform for use with OSMesa


### 0.1.1









* add instructions for consuming MulleGLFW as a CMake subproject via git submodules
* correct the mulle-objc reflection tooling dependency from mulle-objc-list to mulle-objc-tools



* prevent a Wayland `wl_display_sync` callback leak when a UIApplication shuts down
* `os_deinitialize` now calls glfwPollEvents() before glfwTerminate()

## 0.1.0




feature: add Metal backing surface for macOS windows with no GL context

* macOS windows created with `GLFW_NO_API` now get an attached CAMetalLayer, enabling a Metal rendering backend
* new `-backendMetalLayer` accessor vends the CAMetalLayer (as `void *`) to the Metal CG backend
* Metal windows no longer claim the retained/two-context backing store, which relies on GL context sharing Metal does not have
* active-graphics-thread tracking now works for Metal windows without a GL context

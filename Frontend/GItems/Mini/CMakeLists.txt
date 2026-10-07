#sdl2 lib (only when SDL2 is enabled)
if(ENABLE_SDL2)
if(WIN32)
    find_package(SDL2 CONFIG REQUIRED)
    find_package(SDL2_ttf CONFIG REQUIRED)
    find_package(SDL2_image CONFIG REQUIRED)
else()
    include(FindPkgConfig)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET GLOBAL sdl2 SDL2_ttf SDL2_image)
    include_directories(${SDL2_INCLUDE_DIRS})
endif()
endif()

set(MiniC_src_files
	RUBorderComponent.cpp
	RUBorderComponent.h
	RUBackgroundComponent.cpp
	RUBackgroundComponent.h
	RUMouseDown.cpp
	RUMouseDown.h
	RUMouseUp.cpp
	RUMouseUp.h
	RUMouseMotion.cpp
	RUMouseMotion.h
	RUMouseWheel.cpp
	RUMouseWheel.h
	RULoseFocus.cpp
	RULoseFocus.h
	RUKeyDown.cpp
	RUKeyDown.h
	RUKeyUp.cpp
	RUKeyUp.h
)
add_library(MiniC ${MiniC_src_files})
target_link_libraries(MiniC PUBLIC GFX)
if(ENABLE_OPENGL)
	target_link_libraries(MiniC PUBLIC OpenGL::GL)
endif()
if(ENABLE_SDL2)
if(WIN32)
	target_link_libraries(MiniC PUBLIC SDL2::SDL2 SDL2_ttf::SDL2_ttf SDL2_image::SDL2_image)
else()
	target_link_libraries(MiniC PUBLIC PkgConfig::SDL2)
endif()
endif()

install(TARGETS MiniC EXPORT gfxplusplusTargets
    ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME  DESTINATION ${CMAKE_INSTALL_BINDIR})

install(EXPORT gfxplusplusTargets DESTINATION share/gfxplusplus/cmake)


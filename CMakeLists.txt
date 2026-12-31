cmake_minimum_required(VERSION 3.24)
project(Sojuz53 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# SFML 2.6.2 pobiera sie i buduje sam przy pierwszej konfiguracji
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_Declare(sfml
    URL https://github.com/SFML/SFML/archive/refs/tags/2.6.2.tar.gz)
FetchContent_MakeAvailable(sfml)

add_executable(Sojuz53 main.cpp)
if(MSVC)
    target_compile_options(Sojuz53 PRIVATE /utf-8) # cyrylica w kodzie
endif()
target_link_libraries(Sojuz53 PRIVATE sfml-graphics sfml-audio)

# Zasoby (i OpenAL na Windowsie) laduja obok pliku .exe
foreach(dir fonts images music)
    add_custom_command(TARGET Sojuz53 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/${dir} $<TARGET_FILE_DIR:Sojuz53>/${dir})
endforeach()
if(WIN32)
    if(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(ARCH x64)
    else()
        set(ARCH x86)
    endif()
    add_custom_command(TARGET Sojuz53 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${sfml_SOURCE_DIR}/extlibs/bin/${ARCH}/openal32.dll $<TARGET_FILE_DIR:Sojuz53>)
endif()
if(MINGW)
    # Bez nich .exe nie ruszy poza CLionem
    get_filename_component(MINGW_BIN ${CMAKE_CXX_COMPILER} DIRECTORY)
    foreach(dll libgcc_s_seh-1 libstdc++-6 libwinpthread-1)
        if(EXISTS ${MINGW_BIN}/${dll}.dll)
            add_custom_command(TARGET Sojuz53 POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${MINGW_BIN}/${dll}.dll $<TARGET_FILE_DIR:Sojuz53>)
        endif()
    endforeach()
endif()

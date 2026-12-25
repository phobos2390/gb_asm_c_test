cmake_minimum_required(VERSION 3.15)
project(gb_game LANGUAGES C ASM)

# Ensure the toolchain is being used
if(NOT CMAKE_TOOLCHAIN_FILE)
    file(GLOB TOOLCHAIN_FILES toolchains/*.toolchain)
    message("Must pass the toolchain file in as command line argument")
    message("Examples: ")
    foreach(TOOLCHAIN_FILE ${TOOLCHAIN_FILES})
        message("    -DCMAKE_TOOLCHAIN_FILE=${TOOLCHAIN_FILE}")
    endforeach()
endif()

if(${USE_ASM})
    message("Globbing c and ${TARGET_ARCH_EXTENSION} assembly files")
else()
    message("Globbing only c files")
endif()

message("Including ${TOOLCHAIN_INCLUDES}")
include_directories(${TOOLCHAIN_INCLUDES})

# Collect all C and Assembly source files
file(GLOB SOURCES "src/c/*.c"
                  "${TARGET_ARCH_SRC}/*${TARGET_ARCH_EXTENSION}"
)

message("Sources globbed from src/c/*.c and ${TARGET_ARCH_SRC}/*${TARGET_ARCH_EXTENSION}")

file(GLOB APP_SOURCES "src/c/app/*.c"
                      "${TARGET_ARCH_SRC}/app/*${TARGET_ARCH_EXTENSION}"
)

foreach(APP ${APP_SOURCES})
    # Create the executable (CMake treats this as the compilation step)
    get_filename_component(APP_NAME ${APP} NAME_WE)
    message("Building app with name ${APP_NAME} using ${SOURCES}")
    add_executable(${APP_NAME} ${APP} ${SOURCES})

    # Apply flags to compile and assembly steps
    target_compile_options(${APP_NAME} PRIVATE $<$<COMPILE_LANGUAGE:C>:${TOOLCHAIN_FLAGS}>)
    if(${USE_ASM})
        target_compile_options(${APP_NAME} PRIVATE $<$<COMPILE_LANGUAGE:ASM>:${TOOLCHAIN_FLAGS}>)
    endif()

    set(LIBRARY "")
    foreach(LIBRARY ${TARGET_LIBRARIES})
        message("Also including library ${LIBRARY}")
    endforeach()
    
    target_link_libraries(${APP_NAME} ${TARGET_LIBRARIES})

    # Tell the linker to output a Game Boy ROM file (.gb) instead of an executable binary
    target_link_options(${APP_NAME} PRIVATE ${TOOLCHAIN_LINKER_FLAGS})
    set_target_properties(${APP_NAME} PROPERTIES
        SUFFIX "${TARGET_ARCH_BIN_EXTENSION}"
    )

    set(CMAKE_C_LINK_EXECUTABLE
        "<CMAKE_C_COMPILER> <LINK_FLAGS> <OBJECTS> -o <TARGET> <LINK_LIBRARIES>"
    ) 
    #target_link_options(${APP_NAME} PRIVATE -o ${APP_NAME}${TARGET_ARCH_BIN_EXTENSION})
endforeach()

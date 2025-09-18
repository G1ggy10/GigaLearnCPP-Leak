cmake_minimum_required(VERSION 3.21)
cmake_policy(SET CMP0144 NEW)
project(GigaLearnBot LANGUAGES CXX)

# --- Chemins (adapte si besoin) ---
set(TORCH_ROOT        "C:/libtorch"       CACHE PATH "Path to libtorch")
set(ROCKETSIM_ROOT    "C:/RocketSim"      CACHE PATH "Path to RocketSim")
set(RLGYMCPP_ROOT     "C:/RLGymCPP"       CACHE PATH "Path to RLGymCPP")
set(GIGALEARNCPP_ROOT "C:/GigaLearnCPP"   CACHE PATH "Path to GigaLearnCPP")

list(APPEND CMAKE_PREFIX_PATH
    "${TORCH_ROOT}"
    "${ROCKETSIM_ROOT}"
    "${RLGYMCPP_ROOT}"
    "${GIGALEARNCPP_ROOT}"
)

# Try to help find TorchConfig.cmake from TORCH_ROOT
if (NOT DEFINED Torch_DIR)
    if (EXISTS "${TORCH_ROOT}/share/cmake/Torch")
        set(Torch_DIR "${TORCH_ROOT}/share/cmake/Torch" CACHE PATH "Path to TorchConfig.cmake")
    endif()
endif()

# --- Find packages ---
find_package(Torch REQUIRED)
find_package(RocketSim REQUIRED)
find_package(RLGymCPP REQUIRED)
find_package(GigaLearnCPP REQUIRED)

# --- Compiler options ---
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXS_EXTENSIONS OFF)

if (MSVC)
    add_compile_options(/W4 /permissive- /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --- Default build type for single-config generators ---
if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
endif()

if (CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Multi-config generator detected. Available configs: ${CMAKE_CONFIGURATION_TYPES}")
else()
    message(STATUS "Single-config generator. Build type: ${CMAKE_BUILD_TYPE}")
endif()

# --- Sources ---
set(SRC_FILES
    src/ExampleMain.cpp
    # add other sources if any
)

add_executable(${PROJECT_NAME} ${SRC_FILES})

# --- Compile definitions per configuration (compatible multi/single config) ---
target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        $<$<CONFIG:Debug>:_DEBUG>
        $<$<CONFIG:Debug>:DEBUG>
        $<$<NOT:$<CONFIG:Debug>>:NDEBUG>
)

# --- Compile options by configuration ---
if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:/Zi>
        $<$<CONFIG:Release>:/O2>
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Debug>:-g>
        $<$<CONFIG:Release>:-O3>
    )
endif()

# --- Include directories (project + externals) ---
# Always include project src
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Normalize / detect include dirs for external packages (accept CamelCase or UPPERCASE vars)
# Torch include dirs
if (DEFINED TORCH_INCLUDE_DIRS)
    target_include_directories(${PROJECT_NAME} PRIVATE ${TORCH_INCLUDE_DIRS})
elseif (DEFINED Torch_INCLUDE_DIRS)
    target_include_directories(${PROJECT_NAME} PRIVATE ${Torch_INCLUDE_DIRS})
endif()

# RocketSim include
if (DEFINED ROCKETSIM_INCLUDE_DIRS)
    set(_ROCKETSIM_INCLUDES "${ROCKETSIM_INCLUDE_DIRS}")
elseif (DEFINED RocketSim_INCLUDE_DIRS)
    set(_ROCKETSIM_INCLUDES "${RocketSim_INCLUDE_DIRS}")
endif()
if (DEFINED _ROCKETSIM_INCLUDES)
    target_include_directories(${PROJECT_NAME} PRIVATE ${_ROCKETSIM_INCLUDES})
endif()

# RLGymCPP include
if (DEFINED RLGYMCPP_INCLUDE_DIRS)
    set(_RLGYMCPP_INCLUDES "${RLGYMCPP_INCLUDE_DIRS}")
elseif (DEFINED RLGymCPP_INCLUDE_DIRS)
    set(_RLGYMCPP_INCLUDES "${RLGymCPP_INCLUDE_DIRS}")
endif()
if (DEFINED _RLGYMCPP_INCLUDES)
    target_include_directories(${PROJECT_NAME} PRIVATE ${_RLGYMCPP_INCLUDES})
endif()

# GigaLearnCPP include - normalization + fallback to local source + prefer 'public' subfolder if present
set(_GIGA_INCLUDES "")
if (DEFINED GIGALEARNCPP_INCLUDE_DIRS)
    set(_GIGA_INCLUDES "${GIGALEARNCPP_INCLUDE_DIRS}")
elseif (DEFINED GigaLearnCPP_INCLUDE_DIRS)
    set(_GIGA_INCLUDES "${GigaLearnCPP_INCLUDE_DIRS}")
endif()

if (NOT _GIGA_INCLUDES)
    # fallback to the source tree if the package did not provide an include path
    set(_GIGA_INCLUDES "${CMAKE_SOURCE_DIR}/GigaLearnCPP/src")
endif()

# prefer public/ subfolder if headers are there
if (EXISTS "${_GIGA_INCLUDES}/public/GigaLearnCPP/Learner.h")
    set(_GIGA_INCLUDES "${_GIGA_INCLUDES}/public")
elseif (EXISTS "${_GIGA_INCLUDES}/GigaLearnCPP/Learner.h")
    # keep as is
endif()

if (DEFINED _GIGA_INCLUDES)
    target_include_directories(${PROJECT_NAME} PRIVATE ${_GIGA_INCLUDES})
endif()

# --- Link libraries with fallbacks ---
set(LINK_LIBS "")

# Torch: prefer imported target, else fallback to TORCH_LIBRARIES
if (TARGET Torch::Torch)
    message(STATUS "Linking with imported target Torch::Torch")
    list(APPEND LINK_LIBS Torch::Torch)
elseif (TARGET Torch)
    message(STATUS "Linking with imported target Torch")
    list(APPEND LINK_LIBS Torch)
elseif (DEFINED TORCH_LIBRARIES)
    message(STATUS "Torch imported target not found; falling back to TORCH_LIBRARIES")
    list(APPEND LINK_LIBS ${TORCH_LIBRARIES})
    if (DEFINED TORCH_INCLUDE_DIRS)
        target_include_directories(${PROJECT_NAME} PRIVATE ${TORCH_INCLUDE_DIRS})
    endif()
else()
    message(FATAL_ERROR "Torch not found: set TORCH_ROOT or pass -DTorch_DIR (path to TorchConfig.cmake)")
endif()

# RocketSim fallback
if (TARGET RocketSim::RocketSim)
    list(APPEND LINK_LIBS RocketSim::RocketSim)
elseif (DEFINED RocketSim_LIBRARY)
    list(APPEND LINK_LIBS ${RocketSim_LIBRARY})
elseif (DEFINED ROCKETSIM_LIBRARIES)
    list(APPEND LINK_LIBS ${ROCKETSIM_LIBRARIES})
endif()

# RLGymCPP fallback
if (TARGET RLGymCPP::RLGymCPP)
    list(APPEND LINK_LIBS RLGymCPP::RLGymCPP)
elseif (DEFINED RLGymCPP_LIBRARY)
    list(APPEND LINK_LIBS ${RLGymCPP_LIBRARY})
elseif (DEFINED RLGYMCPP_LIBRARIES)
    list(APPEND LINK_LIBS ${RLGYMCPP_LIBRARIES})
endif()

# GigaLearnCPP fallback
if (TARGET GigaLearnCPP::GigaLearnCPP)
    list(APPEND LINK_LIBS GigaLearnCPP::GigaLearnCPP)
elseif (DEFINED GigaLearnCPP_LIBRARY)
    list(APPEND LINK_LIBS ${GigaLearnCPP_LIBRARY})
elseif (DEFINED GIGALEARNCPP_LIBRARIES)
    list(APPEND LINK_LIBS ${GIGALEARNCPP_LIBRARIES})
endif()

# do the linking
if (LINK_LIBS)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${LINK_LIBS})
endif()

# --- Copy LibTorch DLLs on Windows (if present) ---
if (WIN32)
    if (EXISTS "${TORCH_ROOT}/bin")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${TORCH_ROOT}/bin"
                $<TARGET_FILE_DIR:${PROJECT_NAME}>)
    endif()
endif()
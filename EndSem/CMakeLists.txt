cmake_minimum_required(VERSION 3.10)
project(VehicleTrafficSimulatorEndSem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MINGW)
    add_compile_options(-Wall -Wextra -pedantic)
    add_link_options(-static)
elseif(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(ENGINE_SOURCES
    src/TrafficTypes.cpp
    src/SimulationException.cpp
    src/StreamUtils.cpp
    src/InheritanceDemos.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Bike.cpp
    src/Bus.cpp
    src/Truck.cpp
    src/EmergencyVehicle.cpp
    src/VehicleFactory.cpp
    src/TrafficSignal.cpp
    src/Intersection.cpp
    src/TrafficReport.cpp
    src/TrafficSimulator.cpp
)

add_library(traffic_engine_lib STATIC ${ENGINE_SOURCES})

add_executable(traffic_engine src/main.cpp)
target_link_libraries(traffic_engine traffic_engine_lib)

enable_testing()
add_executable(test_endsem tests/test_endsem.cpp)
target_link_libraries(test_endsem traffic_engine_lib)
add_test(NAME EndSemSuite COMMAND test_endsem)

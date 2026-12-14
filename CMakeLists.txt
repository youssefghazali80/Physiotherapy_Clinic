cmake_minimum_required(VERSION 3.16)
project(PhysiotherapyClinic LANGUAGES CXX)

add_executable(physiotherapy_sim
    src/AllQueue.cpp
    src/EU_WaitList.cpp
    src/ElectroResource.cpp
    src/GymResource.cpp
    src/Patient.cpp
    src/Scheduler.cpp
    src/TreatmentResource.cpp
    src/UI.cpp
    src/UltrasoundResource.cpp
    src/X_WaitList.cpp
    src/main.cpp
)
target_include_directories(physiotherapy_sim PRIVATE include)
target_compile_features(physiotherapy_sim PRIVATE cxx_std_17)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME sample_simulation COMMAND physiotherapy_sim
        --input "${CMAKE_CURRENT_SOURCE_DIR}/input_files/patients1.txt"
        --output "${CMAKE_CURRENT_BINARY_DIR}/sample_output.txt" --silent)
    set_tests_properties(sample_simulation PROPERTIES TIMEOUT 20)
endif()

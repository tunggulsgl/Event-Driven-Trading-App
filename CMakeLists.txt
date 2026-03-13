cmake_minimum_required(VERSION 3.10)
project(EvenDrivenTradingApp VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 1. Find the packages
find_package(nlohmann_json CONFIG REQUIRED)
find_package(ixwebsocket CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)

include_directories(include)
file(GLOB_RECURSE SOURCES "src/*.cpp")

# ---> THE MISSING LINE: Tell CMake where our local .lib files live <---
link_directories(${CMAKE_SOURCE_DIR}/lib)

# 2. CREATE THE TARGET FIRST!
add_executable(EvenDrivenTradingApp ${SOURCES}
        include/analytics/KdbRecorder.h
        src/analytics/KdbRecorder.cpp)

# 3. LINK THE LIBRARIES SECOND!
target_link_libraries(EvenDrivenTradingApp PRIVATE
        nlohmann_json::nlohmann_json
        ixwebsocket::ixwebsocket
        OpenSSL::SSL
        OpenSSL::Crypto
        c.lib
)

if(WIN32)
    target_link_libraries(EvenDrivenTradingApp PRIVATE
            ws2_32
            crypt32
            bcrypt
            advapi32
            user32
    )
endif()
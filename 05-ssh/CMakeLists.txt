cmake_minimum_required(VERSION 3.15)
project(ssh_examples CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(libssh REQUIRED)

add_executable(connect_password
    src/ssh_common.cpp
    src/connect_password.cpp
)
target_link_libraries(connect_password PRIVATE ssh)

add_executable(connect_sshconfig
    src/ssh_common.cpp
    src/connect_sshconfig.cpp
)
target_link_libraries(connect_sshconfig PRIVATE ssh)

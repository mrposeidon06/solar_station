# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(http_get)

FILE(GLOB app_sources src/*.c)
target_sources(app PRIVATE ${app_sources})

include(${ZEPHYR_BASE}/samples/net/common/common.cmake)

set(gen_dir ${ZEPHYR_BINARY_DIR}/include/generated/)

generate_inc_file_for_target(
<<<<<<< Updated upstream
        app
        src/sert.der
        ${gen_dir}sert.der.inc
)

=======
    app
    src/certificate.der
    ${gen_dir}/certificate.der.inc
    )
>>>>>>> Stashed changes

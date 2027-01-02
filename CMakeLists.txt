


















cmake_minimum_required(VERSION 3.16)
project(verum-slice C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(VBS_SRC
    src/main.c
    src/tokenizer.c
    src/vbs_model.c
    src/vbs_graph.c
    src/vbs_cpu.c
    src/vbs_dequant.c
    src/vbs_sampling.c
    src/vbs_backend_cpu.c
    src/vbs_backend_gpu.c
    src/vbs_gpu_vendors.c
    src/driver/vbs_drv.c
    src/driver/vbs_drv_turing_enc.c
    src/driver/vbs_drv_turing.c
    src/driver/vbs_drv_rdna2_enc.c
    src/driver/vbs_drv_rdna2.c
    src/driver/vbs_drv_alchemist_enc.c
    src/driver/vbs_drv_alchemist.c
    src/driver/vbs_backend_native.c
    src/vbs_backend_select.c
    src/vbs_backend_test.c
    src/vbs_specializer.c
    src/vbs_specializer_bridge.c
    src/vbs_engine.c
    src/vbs_slice_executor.c
    src/vbs_fabric.c
    src/vbs_planner.c
    src/vbs_profiler.c
    src/vbs_learn.c
    src/vbs_train.c
    src/vbs_block.c
    src/vbs_autonomy.c
    src/vbs_scheduler.c
    src/vbs_autotune.c
    src/vbs_hotpath.c
    src/vbs_cc.c
    src/vbs_loop.c
    src/vbs_fuse.c
    src/vbs_tune.c
    src/compiler/lexer.c
    src/compiler/parser.c
    src/compiler/typecheck.c
    src/compiler/driver.c
    src/compiler/emit_vendors.c
    src/compiler/kernel_emit.c
    src/compiler/kernel_validate.c
)

add_executable(verum-slice ${VBS_SRC})
target_include_directories(verum-slice PRIVATE include)



target_compile_definitions(verum-slice PRIVATE
    _GNU_SOURCE
    VBS_ENABLE_FLINT=1
    VBS_ENABLE_SLATE=1
)

if(APPLE)
    target_compile_definitions(verum-slice PRIVATE VBS_ENABLE_ONYX=1)
    target_link_libraries(verum-slice PRIVATE
        "-framework Foundation" "-framework Metal" "-framework CoreGraphics" objc)
endif()

if(MSVC)


    target_compile_definitions(verum-slice PRIVATE _CRT_SECURE_NO_WARNINGS)
    target_compile_options(verum-slice PRIVATE /W3)
else()
    target_compile_options(verum-slice PRIVATE -Wall -Wextra -O3)
endif()

if(UNIX)
    target_link_libraries(verum-slice PRIVATE dl m pthread)
elseif(MINGW)
    target_link_libraries(verum-slice PRIVATE m)



    target_link_options(verum-slice PRIVATE
        -Wl,--export-all-symbols -Wl,--out-implib,libverum-slice.dll.a)
endif()

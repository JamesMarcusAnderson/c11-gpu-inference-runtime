

















CC ?= $(shell command -v clang 2>/dev/null || command -v gcc 2>/dev/null || echo cc)
CFLAGS := -std=c11 -Wall -Wextra -O3 -Iinclude -D_GNU_SOURCE
LDFLAGS := -ldl -lm -lpthread

UNAME_S := $(shell uname -s)



CORE_SRC := src/main.c \
       src/tokenizer.c \
       src/vbs_model.c \
       src/vbs_graph.c \
       src/vbs_cpu.c \
       src/vbs_dequant.c \
       src/vbs_sampling.c

BACKEND_SRC := src/vbs_backend_cpu.c \
       src/vbs_backend_gpu.c \
       src/vbs_gpu_vendors.c \
       src/driver/vbs_drv.c \
       src/driver/vbs_drv_turing_enc.c \
       src/driver/vbs_drv_turing.c \
       src/driver/vbs_drv_rdna2_enc.c \
       src/driver/vbs_drv_rdna2.c \
       src/driver/vbs_drv_alchemist_enc.c \
       src/driver/vbs_drv_alchemist.c \
       src/driver/vbs_backend_native.c \
       src/vbs_backend_select.c \
       src/vbs_backend_test.c \
       src/vbs_specializer.c \
       src/vbs_specializer_bridge.c

ENGINE_SRC := src/vbs_engine.c \
       src/vbs_slice_executor.c \
       src/vbs_fabric.c \
       src/vbs_planner.c \
       src/vbs_profiler.c

LEARN_SRC := src/vbs_learn.c \
       src/vbs_train.c \
       src/vbs_block.c \
       src/vbs_autonomy.c \
       src/vbs_scheduler.c \
       src/vbs_autotune.c

LOOP_SRC := src/vbs_hotpath.c \
       src/vbs_cc.c \
       src/vbs_loop.c \
       src/vbs_fuse.c \
       src/vbs_tune.c

COMPILER_SRC := src/compiler/lexer.c \
       src/compiler/parser.c \
       src/compiler/typecheck.c \
       src/compiler/driver.c \
       src/compiler/emit_vendors.c \
       src/compiler/kernel_emit.c \
       src/compiler/kernel_validate.c \

SRC := $(CORE_SRC) $(BACKEND_SRC) $(ENGINE_SRC) $(LEARN_SRC) $(LOOP_SRC) $(COMPILER_SRC)

ifeq ($(UNAME_S),Darwin)


    CFLAGS += -DVBS_ENABLE_ONYX=1
    LDFLAGS += -framework Foundation -framework Metal -framework CoreGraphics -lobjc
endif

CFLAGS += -DVBS_ENABLE_FLINT=1 -DVBS_ENABLE_SLATE=1

BIN := verum-slice
CPU_BIN := vbs-cpu
MODEL_TEST := model_e2e_test
HOT_REF_SO := libvbs_hot_ref.so

.PHONY: all clean test test-d mingw

all: $(BIN) $(CPU_BIN) $(HOT_REF_SO)

$(BIN): $(SRC) $(wildcard include/*.h src/*.h)
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $@



$(HOT_REF_SO): src/hotkernels/vbs_hot_ref.c src/hotkernels/vbs_hot_ref_impl.h include/vbs_hotpath.h
	$(CC) -std=c11 -O3 -shared -fPIC -Iinclude -Isrc/hotkernels src/hotkernels/vbs_hot_ref.c -o $@




CPU_SRC := src/vbs_cpu.c src/vbs_model.c src/vbs_dequant.c src/tokenizer.c \
       src/vbs_hotpath.c src/vbs_fuse.c src/vbs_cc.c src/vbs_tune.c
$(CPU_BIN): src/vbs_cpu_main.c $(CPU_SRC) $(wildcard include/*.h)
	$(CC) $(CFLAGS) src/vbs_cpu_main.c $(CPU_SRC) -lm -o $@




$(MODEL_TEST): tests/model_e2e_test.c $(CPU_SRC) $(wildcard include/*.h)
	$(CC) $(CFLAGS) tests/model_e2e_test.c $(CPU_SRC) -lm -o $@









mingw:
	$(MAKE) CC=x86_64-w64-mingw32-gcc LDFLAGS="-lm -Wl,--export-all-symbols -Wl,--out-implib,libverum-slice.dll.a" BIN=verum-slice.exe all

clean:
	rm -f verum-slice verum-slice.exe libverum-slice.dll.a $(CPU_BIN) $(CPU_BIN).exe $(MODEL_TEST) $(HOT_REF_SO) *.o

test: $(BIN) $(MODEL_TEST)
	./$(BIN) --help > /dev/null 2>&1
	./$(BIN) --dequant | grep -q "ALL PASS"
	./$(BIN) --sample | grep -q "ALL PASS"
	./$(MODEL_TEST) | grep -q "ALL PASS"
	./$(BIN) --backends > /dev/null 2>&1
	./$(BIN) --backend-test | grep -q "ALL PASS"
	VK_ICD_FILENAMES=/nonexistent/no-icd-here.json ./$(BIN) --backend-test | grep -q "ALL PASS"
	@echo "make test: all model-free self-checks passed"




test-d: $(BIN) $(HOT_REF_SO)
	sh tools/run_phase_d_demo.sh
autonomy:
	sh autonomy/run.sh

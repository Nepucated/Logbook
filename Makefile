# Targets
TARGET_LIB  := liblb.so
TARGET_EXEC := mainproc

# Dirs
MAIN_DIR  := .
BUILD_DIR := ./build
OBJ_DIR   := $(BUILD_DIR)/obj

# Lib src & obj
SRCS_LIB := $(wildcard $(MAIN_DIR)/src/logbook/*.cpp)
OBJS_LIB := $(patsubst $(MAIN_DIR)/src/logbook/%.cpp, $(MAIN_DIR)/build/obj/logbook/%.o, $(SRCS_LIB))

# Exec src & obj
SRCS_TARG := $(wildcard $(MAIN_DIR)/src/mainproc/*.cpp)
OBJS_TARG := $(patsubst $(MAIN_DIR)/src/mainproc/%.cpp, $(MAIN_DIR)/build/obj/mainproc/%.o, $(SRCS_TARG))

# Includes
INC_LIB  := $(MAIN_DIR)/src/logbook
INC_TARG := $(MAIN_DIR)/src/mainproc

# Flags
CXX       := g++
CXXFLAGS  := -Wall -Wextra -Werror -pedantic -std=c++17 -O2
CPPFLAGS  := -I$(INC_LIB) -I$(INC_TARG)

LDFLAGS   := -L$(BUILD_DIR) -Wl,-rpath,'$$ORIGIN'
LDLIBS    := -llb

# Out dir exists
$(shell mkdir -p $(OBJ_DIR) $(BUILD_DIR))

.PHONY: all clean


all: start_build build_lib build_exec
	@echo "Done."

start_build:
	@echo "Start building"

build_exec: $(BUILD_DIR)/$(TARGET_EXEC)
	@echo "Complete."
	
build_lib: $(BUILD_DIR)/$(TARGET_LIB)
	@echo "Complete."

$(BUILD_DIR)/$(TARGET_EXEC): $(OBJS_TARG)
	@echo "Building executable..."
	@$(CXX) $(LDFLAGS) $(OBJS_TARG) $(LDLIBS) -o $@


$(BUILD_DIR)/$(TARGET_LIB): $(OBJS_LIB)
	@echo "Building library..."
	@$(CXX) $(OBJS_LIB) -shared -o $@


build/obj/mainproc/%.o : src/mainproc/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@


build/obj/logbook/%.o : src/logbook/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -fPIC $< -o $@


clean:
	@rm -rf $(BUILD_DIR)
	@echo "$(BUILD_DIR) cleared"
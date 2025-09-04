# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Icommon/inc -ICLI/inc -IDaemon/inc

# Directories
COMMON_SRC := common/src
CLI_SRC := CLI/src
DAEMON_SRC := Daemon/src

BUILD_DIR := build
BIN_DIR := bin

# Auto-discover all .cpp files
COMMON_CPPS := $(wildcard $(COMMON_SRC)/*.cpp)
CLI_CPPS := $(wildcard $(CLI_SRC)/*.cpp)
DAEMON_CPPS := $(wildcard $(DAEMON_SRC)/*.cpp)

# Convert .cpp -> .o under build/
COMMON_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(COMMON_CPPS))
CLI_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CLI_CPPS))
DAEMON_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(DAEMON_CPPS))

# Binaries
CLI_BIN := $(BIN_DIR)/cli
DAEMON_BIN := $(BIN_DIR)/daemon

# Default target
all: $(CLI_BIN) $(DAEMON_BIN)

# Create bin and build directories if they don't exist
$(shell mkdir -p $(BIN_DIR) $(dir $(COMMON_OBJS)) $(dir $(CLI_OBJS)) $(dir $(DAEMON_OBJS)))

# Link CLI binary
$(CLI_BIN): $(CLI_OBJS) $(COMMON_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Link Daemon binary
$(DAEMON_BIN): $(DAEMON_OBJS) $(COMMON_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rule to compile each .cpp to corresponding .o
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build and binary files
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

.PHONY: all clean

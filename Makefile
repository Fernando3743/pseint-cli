CXX ?= clang++
CXXFLAGS = -std=c++17 -O2 -Wno-invalid-source-encoding -Wno-deprecated-declarations
LDFLAGS =

SRC_DIR = src
BUILD_DIR = build
TARGET = pseint-cli

SRCS = $(SRC_DIR)/main.cpp \
       $(SRC_DIR)/SynCheck.cpp \
       $(SRC_DIR)/Ejecutar.cpp \
       $(SRC_DIR)/Evaluar.cpp \
       $(SRC_DIR)/intercambio.cpp \
       $(SRC_DIR)/ErrorHandler.cpp \
       $(SRC_DIR)/FuncsManager.cpp \
       $(SRC_DIR)/FuncsPredefs.cpp \
       $(SRC_DIR)/new_memoria.cpp \
       $(SRC_DIR)/DataValue.cpp \
       $(SRC_DIR)/utils.cpp \
       $(SRC_DIR)/global.cpp \
       $(SRC_DIR)/LangSettings.cpp \
       $(SRC_DIR)/Keywords.cpp \
       $(SRC_DIR)/strFuncs.cpp \
       $(SRC_DIR)/case_map.cpp \
       $(SRC_DIR)/ProgramaDump.cpp \
       $(SRC_DIR)/TestRunner.cpp \
       $(SRC_DIR)/zcurlib.cpp \
       $(SRC_DIR)/zcurlib_win.cpp \
       $(SRC_DIR)/zcurlib_lnx.cpp

OBJS = $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

all: $(BUILD_DIR) $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean

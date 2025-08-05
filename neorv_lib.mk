# Add include path for library
APP_INC += -I $(PSOC_WIRE_HOME)/include

# Compile all the sources
APP_SRC += $(PSOC_WIRE_HOME)/source/Wire.cpp
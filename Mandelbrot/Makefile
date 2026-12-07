CXX ?= g++
CPPFLAGS ?=
CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic
LDFLAGS ?=
LDLIBS := -lsfml-graphics -lsfml-window -lsfml-system $(LDLIBS)

TARGET := mandelbrot
SOURCES := main.cpp ComplexPlane.cpp
OBJECTS := $(SOURCES:.cpp=.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS) -pthread

%.o: %.cpp ComplexPlane.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++20 -pthread -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread -O2
INCLUDES = 
LIBS = -lpthread

TARGET = DesktopAutomation
SOURCES = main.cpp automation.cpp
OBJECTS = $(SOURCES:.cpp=.o)

.PHONY: all clean install

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

install: $(TARGET)
	mkdir -p build
	cp $(TARGET) build/
	cp index.html style.css script.js build/

run: install
	cd build && ./$(TARGET)
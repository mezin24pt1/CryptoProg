CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
LIBS = -lcryptopp
TARGET = hash_app
SRC = hash.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET) *.o

.PHONY: clean

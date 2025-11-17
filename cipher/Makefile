CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
LIBS = -lcryptopp
TARGET = cipher_app
SRC = cipher.cpp

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET) *.o

.PHONY: clean

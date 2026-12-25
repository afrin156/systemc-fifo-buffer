CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDLIBS = -lsystemc

fifo_sim: src/*.cpp src/*.h
	$(CXX) $(CXXFLAGS) src/main.cpp -o fifo_sim $(LDLIBS)

run: fifo_sim
	./fifo_sim

clean:
	rm -f fifo_sim *.vcd

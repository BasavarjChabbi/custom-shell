myshell: src/main.cpp
	g++ -std=c++17 src/main.cpp -o myshell

clean:
	rm -f myshell
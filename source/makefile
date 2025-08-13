.PHONY:test
test:test.cc
	g++ -std=c++11 $^ -o $@ -L /usr/lib/x86_64-linux-gnu/ -lmysqlclient -lpthread -lboost_system -ljsoncpp
.PHONY:
clean:
	rm -rf test
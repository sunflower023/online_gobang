mysql:mysql.c
	gcc $^ -o $@ -L /usr/lib/x86_64-linux-gnu/ -lmysqlclient
json:json.cc
	g++ -std=c++11 $^ -o $@ -lpthread -lboost_system -ljsoncpp
wsserver:wsserver.cc
	g++ -std=c++11 $^ -o $@ -lpthread -lboost_system
.PHONY:
clean:
	rm -rf wsserver json
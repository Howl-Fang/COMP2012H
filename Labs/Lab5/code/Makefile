CPPFLAGS := -std=c++11 -Wall
OBJS := main.o
SUBMIT = deque.tpp

lab5: package $(OBJS)
	g++ $(CPPFLAGS) -o $@ $(OBJS)

lab5-leak: package $(OBJS)
	g++ $(CPPFLAGS) -fsanitize=address,leak,undefined -o $@ $(OBJS)

%.o : %.cpp
	g++ $(CPPFLAGS) -c $<

clean:
	rm *.o
	rm lab5
	rm CODE.zip
	rm ../CODE.zip

package:
	-zip -D -9 -q CODE $(SUBMIT)
	-cp CODE.zip ../
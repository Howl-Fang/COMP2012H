CPPFLAGS :=-std=c++11 -Wall -Werror=vla
OBJS := document.o search_engine.o

pa3: $(OBJS) main.o
	g++ $(CPPFLAGS) -o $@ $(OBJS) main.o

pa3-leak: $(OBJS) main.o
	g++ $(CPPFLAGS) -fsanitize=address,leak,undefined -o $@ $(OBJS) main.o

pa3-hidden: $(OBJS) main-hidden.o hidden.o
	g++ $(CPPFLAGS) -o $@ $(OBJS) main-hidden.o hidden.o

pa3-hidden-leak: $(OBJS) main-hidden.o hidden.o
	g++ $(CPPFLAGS) -fsanitize=address,leak,undefined -o $@ $(OBJS) main-hidden.o hidden.o


%.o: %.cpp
	g++ $(CPPFLAGS) -c $<

# For grading use only
unpack-test:
	unzip pa3-tests.zip


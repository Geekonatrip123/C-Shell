CC = gcc
CFLAGS = -Wall -Werror -g  
OBJ = main.o prompt.o commonfunc.o IORedirection.o activities.o ping.o iMan.o utils.o hop.o reveal.o fgbg.o proclore.o log.o seek.o neonate.o commands.o
EXEC = Shkok 
all: $(EXEC)
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJ) $(EXEC)
debug: CFLAGS += -g
debug: $(EXEC)
.PHONY: clean

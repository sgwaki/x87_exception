CC=i686-w64-mingw32-gcc
CFLAGS=-mfpmath=387 -mno-sse -mno-sse2
CPPFLAGS=-D_UNICODE -D_WIN32_WINNT=0x0500
LDFLAGS=-municode -mconsole -static-libgcc
EXE=x87_exception.exe
OBJS=x87_exception.o

%.o: %.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

$(EXE): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

.PHONY: clean

clean:
	-$(RM) $(OBJS) $(EXE)

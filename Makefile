pong: t04_pong.c bibtela.c bibtela.h
	cc -Wall -Wextra t04_pong.c bibtela.c -o pong -lncursesw

.PHONY: clean
clean:
	rm -f pong

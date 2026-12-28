files := main.c utils.c ANSI-color-codes.h miniaudio.h utils.h mp3_id3_tags.h

player: $(files)
	cc -Wall -Werror -std=c11 -pedantic -lm -o ./build/player $(files)
run:
	./build/player "/home/pedro/Music/Pink Floyd/1995 - Pulse/1 - 04 - Learning To Fly.mp3"

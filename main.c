#include <stdio.h>
#include <libgen.h>
#include <stdbool.h>
#include "utils.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#define MP3_ID3_TAGS_IMPLEMENTATION
#include "mp3_id3_tags.h"


int play(char *fname);

int main(int argc, char **argv) {
    if(argc < 2) {
        print_message(1, "File name not specified!");
        return 1;
    }

    printf(HGRN"Queue: %d songs"CRESET"\n", argc-1);
    for (int i = 1; i < argc; ++i) {
        printf(HCYN"[%0d of %0d] "CRESET, i, argc-1);
        play(argv[i]);
    }

    return 0;
}

int play(char *fname) {

	mp3_id3_tags tags;
	bool file_have_tags = false;
	if (mp3_id3_has_tags(fname)) {
		mp3_id3_read_tags(fname, &tags);
		file_have_tags = true;
	}

    ma_engine engine;
    ma_sound sound;

    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        print_message(1, "Could not initiate engine (ma_engine_init)");
        return -1;
    }

    if (ma_sound_init_from_file(&engine, fname, 0, NULL, NULL, &sound) != MA_SUCCESS) {
        print_message(1, "Could not load song from file (ma_sound_init_from_file)");
        return -1;
    }

    if (file_have_tags) {
    	printf("Playing: %s from %s ", tags.title, tags.artist);
    } else {
    	printf("playing: %s ", basename(fname));
	}
    ma_sound_start(&sound);

    float sound_length_seconds = 0.0f;
    if (ma_sound_get_length_in_seconds(&sound, &sound_length_seconds) != MA_SUCCESS) {
        print_message(1, "Could not get length (ma_sound_get_length_in_seconds)");
        return -1;
    }

    while (ma_sound_is_playing(&sound)){
        ma_uint64 t = ma_sound_get_time_in_milliseconds(&sound);
        int time_seconds = t/1000;

        char curr_time[9] = {0};
        seconds_to_timestamp(time_seconds, curr_time);
        char total_time[9] = {0};
        seconds_to_timestamp((int)sound_length_seconds, total_time);

        printf(BRED"[%s / %s]"CRESET"\033[15D\033[?25l", curr_time, total_time);
        fflush(stdout);
        sleep(1);
    }

    printf(" : End of playback.\n");
    ma_engine_uninit(&engine);
    return 0;
}

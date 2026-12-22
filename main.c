#include <stdio.h>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

int play(char *fname);
void seconds_to_timestamp(int seconds, char* output);

int main(int argc, char **argv) {
    if(argc < 2) {
        fprintf(stderr, "ERROR: File name not specified!\n");
        return 1;
    }

    printf("Queue: %d songs\n", argc-1);
    for (int i = 1; i < argc; ++i) {
        printf("[%0d of %0d] ", i, argc-1);
        play(argv[i]);
    }

    return 0;
}

int play(char *fname) {
    ma_result result;
    ma_engine engine;
    ma_sound sound;

    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        fprintf(stderr, "\nERROR | ma_engine_init | result = %d\n", result);
        return result;
    }


    result = ma_sound_init_from_file(&engine, fname, 0, NULL, NULL, &sound);
    if (result != MA_SUCCESS) {
        fprintf(stderr, "\nERROR | ma_sound_init_from_file | result = %d\n", result);
        return result;
    }
    printf("playing: %s\n", fname);
    ma_sound_start(&sound);

    float sound_length_seconds = 0.0f;
    ma_result r = ma_sound_get_length_in_seconds(&sound, &sound_length_seconds);
    if (r != MA_SUCCESS) {
        fprintf(stderr, "\nERROR | ma_sound_get_length_in_seconds | result = %d\n", r);
        return result;
    }

    while (ma_sound_is_playing(&sound)){
        ma_uint64 t = ma_sound_get_time_in_milliseconds(&sound);
        int time_seconds = t/1000;

        char curr_time[9] = {0};
        seconds_to_timestamp(time_seconds, curr_time);
        char total_time[9] = {0};
        seconds_to_timestamp((int)sound_length_seconds, total_time);

        printf("\r%s / %s", curr_time, total_time);
        fflush(stdout);
        sleep(1);
    }

    printf(" : End of playback.\n");
    ma_engine_uninit(&engine);
    return 0;
}

void seconds_to_timestamp(int seconds, char *output) {
    int h, m, s;
    h = (seconds/3600);
    m = (seconds -(3600*h))/60;
    s = (seconds -(3600*h)-(m*60));

    if (h == 0) {
        sprintf(output, "%02d:%02d", m, s);
    } else {
        sprintf(output, "%02d:%02d:%02d", h, m, s);
    }
}

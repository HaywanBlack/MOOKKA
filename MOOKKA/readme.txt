COME RUNNARE IL GIOCO

scrivere sul terminale:

gcc main.c -o gioco \
$(pkg-config --cflags --libs allegro-5 allegro_main-5 allegro_image-5 allegro_primitives-5 allegro_font-5)

poi:

./gioco
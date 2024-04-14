gcc -std=c99 -g ./src/*.c -lGL -lGLU -lm -L/usr/lib/x86_64-linux-gnu -lSDL -I/usr/include/SDL -D_GNU_SOURCE=1 -D_REENTRANT -I/usr/include/freetype2 -I/usr/include/libpng16 -lfreetype  -o ./bin/gltris

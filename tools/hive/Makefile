ifeq ($(origin CC),default)
CC = i686-w64-mingw32-gcc
endif
CFLAGS ?= -Os -Wall -s
all: HBENV.EXE HBVER.EXE HIVE.EXE HB3090.EXE HBFILES.EXE

HBENV.EXE: hb.c
	$(CC) $(CFLAGS) $< -o $@ -lversion

HBVER.EXE: HBENV.EXE
	cp $< $@

HIVE.EXE: hb.c
	$(CC) $(CFLAGS) -DPANEL -mwindows $< -o $@ -lversion -lgdi32

HB3090.EXE: jes.c
	$(CC) $(CFLAGS) -mwindows $< -o $@ -lgdi32

HBFILES.EXE: files.c
	$(CC) $(CFLAGS) -mwindows $< -o $@ -lcomdlg32 -lgdi32 -lole32

.PHONY: all

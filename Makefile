# Détecter l'OS
UNAME_S := $(shell uname -s)

CC  = gcc
PP  = g++
CMP = #$(CXX)
CAR = ar

MODE ?= debug
CFLAGS_COMMON  := -m64 -Wall -fmessage-length=0
CFLAGS_DEBUG   := -O0 -DDEBUG -g -fno-omit-frame-pointer
CFLAGS_RELEASE := -O2 -DNDEBUG
#CFLAGS   = -O2 -g -m64 -Wall -fmessage-length=0
#CFLAGS   = -O0 -g -m64 -Wall -fmessage-length=0 -DNDEBUG
CFLAGS   = $(CFLAGS_COMMON) $(CFLAGS_$(shell echo $(MODE) | tr a-z A-Z))
CPPFLAGS = $(CFLAGS) -std=c++14

STATIC_FLAGS =
ifeq ($(MODE),release)
	STATIC_FLAGS = -flto
endif
ifeq ($(UNAME_S), Linux)
	DYNAMIC_FLAGS = -fPIC -fvisibility=hidden
else
	DYNAMIC_FLAGS = -fPIC -DC_UTILS_EXPORTS -DDYNAMIC_API_COMPILATION
endif

ARFLAGS = rcs

GCC	= $(CC)  $(CFLAGS)
GPP	= $(PP)  $(CPPFLAGS)
AR  = $(CAR) $(ARFLAGS)


SDIR	= src
IDIR	= inc
LDIR	= lib
ODIR	= obj
TDIR	= bin

STATIC_DIR  = $(ODIR)/static
DYNAMIC_DIR = $(ODIR)/dynamic
STATIC_OBJS  = $(STATIC_DIR)/IO_utils.o $(STATIC_DIR)/string_utils.o $(STATIC_DIR)/tst.o
DYNAMIC_OBJS = $(DYNAMIC_DIR)/IO_utils.o $(DYNAMIC_DIR)/string_utils.o $(DYNAMIC_DIR)/tst.o

API_MODE  ?= static
OBJS_DIR   = $($(shell echo $(API_MODE) | tr a-z A-Z)_DIR)
OBJS       = $(OBJS_DIR)/IO_utils.o $(OBJS_DIR)/string_utils.o $(OBJS_DIR)/tst.o
OBJS_FLAGS = $($(shell echo $(API_MODE) | tr a-z A-Z)_FLAGS)

TARGET	= c_utils
LIBNAME = lib$(TARGET)
LIBNAME_STATIC  = $(LIBNAME).a
ifeq ($(UNAME_S), Linux)
	LIBNAME_DYNAMIC = $(LIBNAME).so
else
	LIBNAME_DYNAMIC = $(LIBNAME).dll
endif

PREFIX = /usr/local
LIBDIR = lib
INCDIR = include
PKGDIR = pkgconfig

VERSION = 1.0.0

PC_FOLD = $(LDIR)/pkgconfig
PC_FILE = $(TARGET).pc

all: debug_static debug_dynamic

include bld/Makefile_tests

$(PC_FOLD)/$(PC_FILE):
	mkdir -p $(PC_FOLD)
	printf "prefix=$(PREFIX)\n\
	exec_prefix=\$${prefix}\n\
	libdir=\$${prefix}/$(LIBDIR)\n\
	includedir=\$${prefix}/$(INCDIR)/$(TARGET)\n\
	\n\
	Name: $(TARGET)\n\
	Description: Librairie $(TARGET)\n\
	Version: $(VERSION)\n\
	Cflags: -I\$${includedir}\n\
	Libs: -L\$${libdir} -l$(TARGET)" > $(PC_FOLD)/$(PC_FILE)
#ifeq ($(UNAME_S), Linux)
#	printf "Libs: -L\$${libdir} -l:$(LIBNAME_DYNAMIC)\n\
#	Libs.private: -I\$${includedir} -l:$(LIBNAME_STATIC)" >> $(PC_FOLD)/$(PC_FILE)
#else
#	printf "Libs: -L\$${libdir} -l:$(LIBNAME_DYNAMIC).a\n\
#	Libs.private: -I\$${includedir} -l:$(LIBNAME_STATIC)" >> $(PC_FOLD)/$(PC_FILE)
#endif


$(OBJS_DIR)/IO_utils.o: $(SDIR)/IO_utils.c
	mkdir -p $(OBJS_DIR)
	$(GCC) $(OBJS_FLAGS) -o $@ -c $^ -I $(IDIR)

$(OBJS_DIR)/string_utils.o: $(SDIR)/string_utils.c
	mkdir -p $(OBJS_DIR)
	$(GCC) $(OBJS_FLAGS) -o $@ -c $^ -I $(IDIR)

$(OBJS_DIR)/tst.o: $(SDIR)/tst.c
	mkdir -p $(OBJS_DIR)
	$(GCC) $(OBJS_FLAGS) -o $@ -c $^ -I $(IDIR)

#static_api: $(STATIC_OBJS)
#	mkdir -p $(LDIR)
#	$(AR) -o $(LDIR)/$(LIBNAME_STATIC) $(STATIC_OBJS)

#dynamic_api: $(DYNAMIC_OBJS)
#	mkdir -p $(LDIR)
#ifeq ($(UNAME_S), Linux)
#	gcc -shared -o $(LDIR)/$(LIBNAME_DYNAMIC) $(DYNAMIC_OBJS)
#else
#	gcc -shared -o $(LDIR)/$(LIBNAME_DYNAMIC) $(DYNAMIC_OBJS) \
#	-Wl,--out-implib,$(LDIR)/$(LIBNAME_DYNAMIC).a
#endif

#$(TARGET): static_api dynamic_api
$(TARGET): $(OBJS)
	mkdir -p $(LDIR)
ifeq ($(API_MODE),static)
	$(AR) -o $(LDIR)/$(LIBNAME_STATIC) $(STATIC_OBJS)
else
ifeq ($(UNAME_S), Linux)
	$(GCC) $(OBJS_FLAGS) -shared -o $(LDIR)/$(LIBNAME_DYNAMIC) $(DYNAMIC_OBJS)
else
	$(GCC) $(OBJS_FLAGS) -shared -o $(LDIR)/$(LIBNAME_DYNAMIC) $(DYNAMIC_OBJS) \
	-Wl,--out-implib,$(LDIR)/$(LIBNAME_DYNAMIC).a
endif
endif

clean:
	rm -Rf $(STATIC_DIR)
	rm -Rf $(DYNAMIC_DIR)
	rm -f $(PC_FOLD)/$(PC_FILE)
	rm -f $(LDIR)/$(LIBNAME_STATIC)
	rm -f $(LDIR)/$(LIBNAME_DYNAMIC)
ifneq ($(UNAME_S), Linux)
	rm -f $(LDIR)/$(LIBNAME_DYNAMIC).a
endif

.PHONY:    all build rebuild install uninstall reinstall debug release debug_static debug_dynamic release_static release_dynamic clean

build:     $(TARGET) $(PC_FOLD)/$(PC_FILE)
rebuild:   clean build

install:   all
	mkdir -p $(DESTDIR)$(PREFIX)/$(LIBDIR)
	mkdir -p $(DESTDIR)$(PREFIX)/$(INCDIR)/$(TARGET)
	mkdir -p $(DESTDIR)$(PREFIX)/$(PKGDIR)
	cp $(LDIR)/$(LIBNAME_STATIC) $(DESTDIR)$(PREFIX)/$(LIBDIR)
	cp $(LDIR)/$(LIBNAME_DYNAMIC) $(DESTDIR)$(PREFIX)/$(LIBDIR)
ifneq ($(UNAME_S), Linux)
	cp $(LDIR)/$(LIBNAME_DYNAMIC).a $(DESTDIR)$(PREFIX)/$(LIBDIR)
endif
	cp -R inc/* $(DESTDIR)$(PREFIX)/$(INCDIR)/$(TARGET)
	cp $(PC_FOLD)/$(PC_FILE) $(DESTDIR)$(PREFIX)/$(PKGDIR)

uninstall:
	rm  -f $(DESTDIR)$(PREFIX)/$(LIBDIR)/$(LIBNAME_STATIC)
	rm  -f $(DESTDIR)$(PREFIX)/$(LIBDIR)/$(LIBNAME_DYNAMIC)
ifneq ($(UNAME_S), Linux)
	rm  -f $(DESTDIR)$(PREFIX)/$(LIBDIR)/$(LIBNAME_DYNAMIC).a
endif
	rm -Rf $(DESTDIR)$(PREFIX)/$(INCDIR)/$(TARGET)
	rm  -f $(DESTDIR)$(PREFIX)/$(PKGDIR)/$(PC_FILE)
reinstall: uninstall install
debug_static:
	$(MAKE) build MODE=debug API_MODE=static
debug_dynamic:
	$(MAKE) build MODE=debug API_MODE=dynamic
release_static:
	$(MAKE) build MODE=release API_MODE=static
release_dynamic:
	$(MAKE) build MODE=release API_MODE=dynamic
debug: debug_static debug_dynamic
release: release_static release_dynamic

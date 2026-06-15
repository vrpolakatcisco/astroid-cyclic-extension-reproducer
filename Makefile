PYTHON ?= python
CC ?= gcc

EXT_SUFFIX := $(shell $(PYTHON) -c "import sysconfig; print(sysconfig.get_config_var('EXT_SUFFIX'))")
PY_INCLUDE := $(shell $(PYTHON) -c "import sysconfig; print(sysconfig.get_paths()['include'])")

CFLAGS ?= -O0 -g -Wall -Wextra -fPIC
LDFLAGS ?= -shared

.PHONY: all clean

all: tinycycle$(EXT_SUFFIX)

tinycycle$(EXT_SUFFIX): tinycycle.c
	$(CC) $(CFLAGS) -I$(PY_INCLUDE) $(LDFLAGS) $< -o $@

clean:
	rm -f tinycycle*.so

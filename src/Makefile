## Haiku Generic Makefile v2.6 ##

NAME = Globe
TYPE = APP
APP_MIME_SIG = application/x-vnd.hGlobe

SRCS = AboutWindow.cpp \
	EditorWindow.cpp \
	GlobeApp.cpp \
	RemoteTransfer.cpp \
	SyntaxHighlighter.cpp \
	TagTools.cpp

RDEFS = Globe.rdef
RSRCS =

LIBS = be tracker translation $(STDCPPLIBS)
LIBPATHS =
SYSTEM_INCLUDE_PATHS =
LOCAL_INCLUDE_PATHS =

OPTIMIZE :=
LOCALES =
DEFINES =
WARNINGS = ALL
SYMBOLS :=
DEBUGGER :=
COMPILER_FLAGS = -std=c++17
LINKER_FLAGS =
APP_VERSION :=
DRIVER_PATH =

DEVEL_DIRECTORY := \
	$(shell findpaths -r "makefile_engine" B_FIND_PATH_DEVELOP_DIRECTORY)
include $(DEVEL_DIRECTORY)/etc/makefile-engine

PACKAGE_VERSION := $(shell sed -n 's/.*short_info = "Globe \([^"]*\)".*/\1/p' Globe.rdef)
PACKAGE_REVISION ?= 1
PACKAGE_ARCH ?= $(shell getarch)
HPKG_OUTPUT_DIR ?= $(abspath ../dist)

.PHONY: hpkg
hpkg: $(TARGET)
	@set -eu; \
	test -n "$(PACKAGE_VERSION)" || { echo "Cannot read Globe version from Globe.rdef." >&2; exit 1; }; \
	test -n "$(PACKAGE_ARCH)" || { echo "Cannot determine package architecture with getarch." >&2; exit 1; }; \
	test -x "$(TARGET)" || { echo "Globe executable missing: '$(TARGET)'." >&2; exit 1; }; \
	case "$(PACKAGE_REVISION)" in \
		''|0*|*[!0-9]*) echo "PACKAGE_REVISION must be a positive integer." >&2; exit 1 ;; \
	esac; \
	mkdir -p "$(HPKG_OUTPUT_DIR)"; \
	output="$(abspath $(HPKG_OUTPUT_DIR))/globe-$(PACKAGE_VERSION)-$(PACKAGE_REVISION)-$(PACKAGE_ARCH).hpkg"; \
	if [ -e "$$output" ]; then \
		echo "Package already exists: $$output. Set PACKAGE_REVISION to a new revision." >&2; \
		exit 1; \
	fi; \
	stage=$$(mktemp -d "$${TMPDIR:-/tmp}/globe-package.XXXXXX"); \
	step="staging Globe"; \
	trap 'result=$$?; rm -rf "$$stage"; if [ "$$result" -ne 0 ]; then echo "Globe packaging failed while $$step (exit $$result)." >&2; fi' EXIT; \
	trap 'exit 1' HUP INT TERM; \
	mkdir -p "$$stage/root/apps" "$$stage/root/bin" \
		"$$stage/root/data/deskbar/menu/Applications" "$$stage/root/data/licenses"; \
	copyattr --data -- "$(TARGET)" "$$stage/root/apps/Globe"; \
	ln -s ../apps/Globe "$$stage/root/bin/Globe"; \
	ln -s ../../../../apps/Globe "$$stage/root/data/deskbar/menu/Applications/Globe"; \
	cp ../Globe-Original/LICENSE "$$stage/root/data/licenses/GPL v2"; \
	cp ../third_party/material-symbols/LICENSE "$$stage/root/data/licenses/Apache v2"; \
	sed -e 's/@VERSION@/$(PACKAGE_VERSION)/g' \
		-e 's/@REVISION@/$(PACKAGE_REVISION)/g' -e 's/@ARCH@/$(PACKAGE_ARCH)/g' \
		../packaging/PackageInfo.in > "$$stage/root/.PackageInfo"; \
	step="creating the HPKG"; \
	package create -C "$$stage/root" "$$stage/$${output##*/}"; \
	step="moving the HPKG into the output directory"; \
	mv -n "$$stage/$${output##*/}" "$$output"; \
	test ! -e "$$stage/$${output##*/}"; \
	echo "Created $$output"

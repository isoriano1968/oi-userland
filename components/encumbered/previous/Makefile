#
# This file and its contents are supplied under the terms of the
# Common Development and Distribution License ("CDDL"), version 1.0.
# You may only use this file in accordance with the terms of version
# 1.0 of the CDDL.
#
# A full copy of the text of the CDDL should have accompanied this
# source.  A copy of the CDDL is also available via the Internet at
# http://www.illumos.org/license/CDDL.
#

#
# Copyright 2026 Ignacio Soriano
#

BUILD_STYLE=cmake
BUILD_BITS=64
USE_PARALLEL_BUILD=yes
include ../../../make-rules/shared-macros.mk

# Previous is developed in SVN only; this is trunk r1847, the Previous 4.4
# release, from the git-svn mirror.
COMPONENT_GIT_HASH=	ce84b442f570ec58c227c2ab6826f06b8dd7c5c5

COMPONENT_NAME=		previous
COMPONENT_VERSION=	4.4
COMPONENT_SUMMARY=	NeXT computer emulator (NeXTcube, NeXTstation, NeXTdimension)
COMPONENT_PROJECT_URL=	http://previous.alternative-system.com/
COMPONENT_FMRI=		emulators/$(COMPONENT_NAME)
COMPONENT_CLASSIFICATION=Applications/System Utilities
COMPONENT_SRC=		$(COMPONENT_NAME)-$(COMPONENT_GIT_HASH)
COMPONENT_ARCHIVE=	$(COMPONENT_SRC).tar.gz
COMPONENT_ARCHIVE_URL=	https://github.com/jfabienke/previous/archive/$(COMPONENT_GIT_HASH).tar.gz
COMPONENT_ARCHIVE_HASH=	sha256:93d5c883db43b3fed206727cc5b29ebf78e6d2414cc4606018c6c2f55d8a5e02
COMPONENT_LICENSE=	GPLv2
COMPONENT_LICENSE_FILE=	gpl.txt

TEST_TARGET=$(NO_TESTS)
# Upstream ships the NeXT boot ROM images the emulator needs (NeXT copyright).
include $(WS_MAKE_RULES)/encumbered.mk
include $(WS_MAKE_RULES)/common.mk

PATH=$(PATH.gnu)

CMAKE_OPTIONS+=	-DCMAKE_BUILD_TYPE=Release
CMAKE_OPTIONS+=	-DSDL3_DIR=$(USRLIBDIR64)/cmake/SDL3

# The bundled slirp sizes its u_int types from SIZEOF_* (no configure check
# for it, and illumos lacks u_int16_t); the sockets are in libsocket/libnsl.
CFLAGS+=	-D__EXTENSIONS__ -DSIZEOF_SHORT=2 -DSIZEOF_INT=4
CXXFLAGS+=	-D__EXTENSIONS__ -DSIZEOF_SHORT=2 -DSIZEOF_INT=4
LDFLAGS+=	-lsocket -lnsl

# Upstream installs the binaries, the ROMs and its icon as a BMP; add the
# Freedesktop.org files, icons and manual pages.
MAGICK=		/usr/bin/magick
PREV_ICON=	$(SOURCE_DIR)/src/Previous-icon.bmp
PREV_ICONDIR=	$(PROTO_DIR)$(USRSHAREDIR)/icons/hicolor
COMPONENT_POST_INSTALL_ACTION += \
	$(INSTALL) -D -m 0444 $(COMPONENT_DIR)/files/previous.desktop \
		$(PROTO_DIR)$(USRSHAREDIR)/applications/previous.desktop ; \
	$(INSTALL) -D -m 0444 $(COMPONENT_DIR)/files/previous.1 \
		$(PROTO_DIR)$(USRSHAREDIR)/man/man1/previous.1 ; \
	$(INSTALL) -D -m 0444 $(COMPONENT_DIR)/files/ditool.1 \
		$(PROTO_DIR)$(USRSHAREDIR)/man/man1/ditool.1 ; \
	$(INSTALL) -D -m 0444 $(SOURCE_DIR)/readme.previous.txt \
		$(PROTO_DIR)$(USRSHAREDIR)/doc/previous/readme.previous.txt ; \
	for s in 16 22 24 32 48 64 128 256 512; do \
		$(MKDIR) $(PREV_ICONDIR)/$${s}x$${s}/apps ; \
		$(MAGICK) "$(PREV_ICON)" -resize $${s}x$${s} -strip \
			PNG32:$(PREV_ICONDIR)/$${s}x$${s}/apps/previous.png ; \
	done

PKGMOGRIFY_TRANSFORMS+=	$(COMPONENT_DIR)/previous-depend.transform

# Manually added build dependencies
REQUIRED_PACKAGES += image/imagemagick

# Auto-generated dependencies
REQUIRED_PACKAGES += $(GCC_RUNTIME_PKG)
REQUIRED_PACKAGES += $(GXX_RUNTIME_PKG)
REQUIRED_PACKAGES += $(READLINE_PKG)
REQUIRED_PACKAGES += image/library/libpng16
REQUIRED_PACKAGES += library/sdl3
REQUIRED_PACKAGES += system/library
REQUIRED_PACKAGES += system/library/libpcap
REQUIRED_PACKAGES += system/library/math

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
# Copyright 2026 isoriano1968
#
BUILD_BITS=		64
USE_PARALLEL_BUILD=	yes

include ../../../make-rules/shared-macros.mk

COMPONENT_NAME=		vice
COMPONENT_VERSION=	3.10
# 1: the illumos USB joystick driver (hid HIDIOCGRDESC + libusbhid)
COMPONENT_REVISION=	1
COMPONENT_SUMMARY=	VICE, the Versatile Commodore Emulator
COMPONENT_DESCRIPTION=	Emulators for the Commodore C64, C128, VIC-20, PET, Plus/4, C16, CBM-II and the C64 DTV, with the GTK3 user interface
COMPONENT_PROJECT_URL=	https://vice-emu.sourceforge.io/
COMPONENT_SRC=		$(COMPONENT_NAME)-$(COMPONENT_VERSION)
COMPONENT_ARCHIVE=	$(COMPONENT_SRC).tar.gz
COMPONENT_ARCHIVE_HASH=	\
	sha256:8e5bac18cbcb9f192380ad3ef881f8790f5b75c41d7b3da65d831985d864d6d1
COMPONENT_ARCHIVE_URL=	https://downloads.sourceforge.net/project/vice-emu/releases/$(COMPONENT_ARCHIVE)
COMPONENT_FMRI=		desktop/emulators/vice
COMPONENT_CLASSIFICATION=	Applications/Games
COMPONENT_LICENSE=	GPL-2.0-or-later
COMPONENT_LICENSE_FILE=	COPYING

include $(WS_MAKE_RULES)/common.mk

# No build paths in the binaries (debug info, __FILE__); make-rules have no global prefix map;
# see also patches/04-configure-flags-options-only.patch.
PREFIX_MAPS =	-ffile-prefix-map=$(WS_TOP)=.
PREFIX_MAPS +=	-ffile-prefix-map=$(SOURCE_DIR)=$(COMPONENT_SRC)
PREFIX_MAPS +=	-ffile-prefix-map=$(BUILD_DIR)=build
# gas (DWARF 5) records the working directory itself
PREFIX_MAPS +=	-Wa,--debug-prefix-map,$(WS_TOP)=.
PREFIX_MAPS +=	-Wa,--debug-prefix-map,$(SOURCE_DIR)=$(COMPONENT_SRC)
PREFIX_MAPS +=	-Wa,--debug-prefix-map,$(BUILD_DIR)=build
CFLAGS +=	$(PREFIX_MAPS)
CXXFLAGS +=	$(PREFIX_MAPS)

# The build needs GNU file (--mime-encoding).
PATH=	$(PATH.gnu)

# configure.ac and src/arch/gtk3/joystickdrv/Makefile.am are patched.
COMPONENT_PREP_ACTION += ( cd $(@D) && PATH="$(PATH)" $(AUTORECONF) -fi ) ;

CONFIGURE_OPTIONS +=	--enable-gtk3ui
# no -march=native (resid): the package must run on any CPU of the arch
CONFIGURE_OPTIONS +=	--disable-arch
CONFIGURE_OPTIONS +=	--enable-desktop-files
CONFIGURE_OPTIONS +=	--enable-ethernet
CONFIGURE_OPTIONS +=	--disable-realdevice
CONFIGURE_OPTIONS +=	--disable-hardsid
CONFIGURE_OPTIONS +=	--disable-pdf-docs
CONFIGURE_OPTIONS +=	--with-resid
CONFIGURE_OPTIONS +=	--with-fastsid
CONFIGURE_OPTIONS +=	--with-flac
CONFIGURE_OPTIONS +=	--with-vorbis
CONFIGURE_OPTIONS +=	--with-mpg123
CONFIGURE_OPTIONS +=	--with-lame
CONFIGURE_OPTIONS +=	--with-gif
CONFIGURE_OPTIONS +=	--with-png
CONFIGURE_OPTIONS +=	--with-libcurl
CONFIGURE_OPTIONS +=	--without-alsa
CONFIGURE_OPTIONS +=	--without-oss

# The build scripts use bash.
CONFIGURE_ENV +=	CONFIG_SHELL=/usr/bin/bash
COMPONENT_BUILD_ARGS +=	SHELL=/usr/bin/bash

# make install installs no manual; ship the HTML one (Help -> Manual opens
# it, patches/03-help-html-manual.patch).
VICE_HTMLDIR =	$(PROTO_DIR)$(USRSHAREDOCDIR)/vice/html
COMPONENT_POST_INSTALL_ACTION += \
	$(MKDIR) $(VICE_HTMLDIR) && \
	$(CP) $(@D)/doc/html/vice_*.html $(VICE_HTMLDIR)/ && \
	$(CP) -r $(SOURCE_DIR)/doc/html/fonts $(SOURCE_DIR)/doc/html/images \
	    $(SOURCE_DIR)/doc/html/vice.css $(SOURCE_DIR)/doc/html/latofonts.css \
	    $(VICE_HTMLDIR)/ ;

# Manually added build dependencies
REQUIRED_PACKAGES += developer/xa65
REQUIRED_PACKAGES += developer/lexer/flex
REQUIRED_PACKAGES += system/extended-system-utilities
REQUIRED_PACKAGES += desktop/xdg/xdg-utils
REQUIRED_PACKAGES += text/file
# <sys/usb/clients/hid/hid.h> with the hid(4D) HIDIOCGRDESC ioctl
REQUIRED_PACKAGES += system/header/header-usb

# Auto-generated dependencies
REQUIRED_PACKAGES += $(GCC_RUNTIME_PKG)
REQUIRED_PACKAGES += $(GXX_RUNTIME_PKG)
REQUIRED_PACKAGES += audio/mpg123
REQUIRED_PACKAGES += codec/flac
REQUIRED_PACKAGES += codec/flac-15
REQUIRED_PACKAGES += gnome/accessibility/at-spi2-core
REQUIRED_PACKAGES += image/library/libpng16
REQUIRED_PACKAGES += library/audio/pulseaudio
REQUIRED_PACKAGES += library/desktop/cairo
REQUIRED_PACKAGES += library/desktop/gdk-pixbuf
REQUIRED_PACKAGES += library/desktop/gtk3
REQUIRED_PACKAGES += library/desktop/pango
REQUIRED_PACKAGES += library/giflib
REQUIRED_PACKAGES += library/glib2
REQUIRED_PACKAGES += library/libogg
REQUIRED_PACKAGES += library/libusb-1
REQUIRED_PACKAGES += library/libvorbis
REQUIRED_PACKAGES += library/zlib
REQUIRED_PACKAGES += service/opengl/ogl-select
REQUIRED_PACKAGES += system/library
REQUIRED_PACKAGES += system/library/fontconfig
REQUIRED_PACKAGES += system/library/libpcap
REQUIRED_PACKAGES += system/library/math
REQUIRED_PACKAGES += system/library/usb/libusbhid
REQUIRED_PACKAGES += web/curl
REQUIRED_PACKAGES += x11/library/libglew
REQUIRED_PACKAGES += x11/library/libx11

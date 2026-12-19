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
# Copyright 2015 Alexander Pyhalov
# Copyright 2016-2018 Aurelien Larcher
#

include ../../../make-rules/shared-macros.mk
include $(WS_MAKE_RULES)/x11.mk

COMPONENT_NAME=         xorg-server
COMPONENT_VERSION=      21.1.25
COMPONENT_REVISION=	3
COMPONENT_SUMMARY=      Xorg - X11R7 X server
COMPONENT_SRC=          $(COMPONENT_NAME)-$(COMPONENT_VERSION)
COMPONENT_ARCHIVE=      $(COMPONENT_SRC).tar.xz
COMPONENT_ARCHIVE_HASH= \
	sha256:6ad4e3c7b59a309b32c92e5c15ce1267110f9e13f1ac78da62361a628da1a0eb
COMPONENT_ARCHIVE_URL=  \
	https://www.x.org/releases/individual/xserver/$(COMPONENT_ARCHIVE)
COMPONENT_PROJECT_URL=  https://www.x.org/
COMPONENT_CLASSIFICATION=System/X11
COMPONENT_LICENSE_FILE= COPYING
COMPONENT_LICENSE=      MIT

TEST_TARGET= $(NO_TESTS)

include $(WS_MAKE_RULES)/common.mk

COMPONENT_POST_UNPACK_ACTION +=  ( cp -r $(COMPONENT_DIR)/srcs/* $(SOURCE_DIR))

# Missing files in build dir for configure without this.
COMPONENT_PRE_CONFIGURE_ACTION = (cp -a $(SOURCE_DIR)/* $(@D) &&\
                                  cd $(@D) && PATH="$(PATH)" autoreconf --install --force )

# Enabling gcc optimization leads to crashes
gcc_OPT =

# Make gcc-14 happy
CFLAGS += -Wno-error=incompatible-pointer-types
CFLAGS += -Wno-error=implicit-function-declaration

CPPFLAGS += -DSUNSOFT -DTSOL
CPPFLAGS += -I$(USRINCDIR)/pixman-1
CPPFLAGS += -I$(USRINCDIR)/X11/dri
CPP = $(CC) -E -std=gnu99

# Default linker options cause crash in glx due to invalid DRI2Connect
LD_B_DIRECT=
LD_Z_IGNORE=

# Disable epoll on illumos
# autoconf 2.72+ selects -std=gnu23, where bool is a keyword; xf86Opt.h uses
# bool as a member name.
CONFIGURE_ENV+= ac_cv_prog_cc_c23=no
CONFIGURE_ENV+= ac_cv_func_epoll_ctl=no
CONFIGURE_ENV+= ac_cv_func_epoll_create1=no

# From X11 S12 module:
# Pass linker mapfile listing symbols that modules can count on resolving
# from the Xorg binary itself
XORG_EXTERNS_FILE = mapfile-Xorg-externs.$(MACH)
XORG_EXTERNS_FLAG = -Wl,-M,$(COMPONENT_DIR)/$(XORG_EXTERNS_FILE)
COMPONENT_BUILD_ENV += XORG_EXTERNS_FLAG='$(XORG_EXTERNS_FLAG)'
COMPONENT_BUILD_ENV += LD_SHARED_OPTIONS='-M $(COMPONENT_DIR)/$(XORG_EXTERNS_FILE)'

LDFLAGS += -L$(X11_SERVERLIBS_DIR) -R$(X11_SERVERLIBS_DIR)

CONFIGURE_SCRIPT = $(@D)/configure

CONFIGURE_OPTIONS += --disable-dependency-tracking
CONFIGURE_OPTIONS += --bindir=$(USRBINDIR)
CONFIGURE_OPTIONS += --disable-install-setuid
CONFIGURE_OPTIONS += --disable-static
CONFIGURE_OPTIONS += --disable-unit-tests
CONFIGURE_OPTIONS += --disable-xwin
CONFIGURE_OPTIONS += --disable-xnest
CONFIGURE_OPTIONS += --disable-systemd-logind
CONFIGURE_OPTIONS += --enable-dri
CONFIGURE_OPTIONS += --enable-dri2
CONFIGURE_OPTIONS += --enable-dri3
CONFIGURE_OPTIONS += --enable-glamor
CONFIGURE_OPTIONS += --enable-glx
CONFIGURE_OPTIONS += --enable-kdrive
CONFIGURE_OPTIONS += --enable-shared
CONFIGURE_OPTIONS += --enable-xcsecurity
CONFIGURE_OPTIONS += --enable-xephyr
CONFIGURE_OPTIONS += --enable-xdm-auth-1
CONFIGURE_OPTIONS += --enable-xdmcp
CONFIGURE_OPTIONS += --prefix=/usr
CONFIGURE_OPTIONS += --with-builderstring="Solaris ABI: $(BITS)-bit"
CONFIGURE_OPTIONS += --with-default-font-path='catalogue:/etc/X11/fontpath.d'
CONFIGURE_OPTIONS += --with-default-xkb-model=pc105
CONFIGURE_OPTIONS += --with-log-dir=/var/log
CONFIGURE_OPTIONS += --with-module-dir=$(X11_SERVERMODS_DIR)
CONFIGURE_OPTIONS += --with-os-name="`uname -srm`"
# dtrace -G writes the build hosts uname into the USDT object: the wrapper
# (tools/dtrace-neutral) replaces its node name with localhost.
CONFIGURE_ENV += DTRACE=$(WS_TOOLS)/dtrace-neutral
CONFIGURE_OPTIONS += --with-vendor-name="Project OpenIndiana"
CONFIGURE_OPTIONS += --with-vendor-web="http://openindiana.org"
CONFIGURE_OPTIONS += --with-xkb-output=/var/run/xkb
CONFIGURE_OPTIONS += --with-xkb-bin-directory=/usr/bin

CONFIGURE_ENV += CPPFLAGS="$(CPPFLAGS)"
CONFIGURE_ENV += CPP="$(CPP)"
CONFIGURE_ENV += LDFLAGS="$(LDFLAGS) -lm"
CONFIGURE_ENV += GL_CFLAGS="-I/usr/include/mesa -L$(MESA_XSERVERLIBS_DIR)"
CONFIGURE_ENV += XSERVERCFLAGS_CFLAGS="-DHAS_FCHOWN -DHAS_STICKY_DIR_BIT -D_REENTRANT -D_POSIX_PTHREAD_SEMANTICS -DXTHREADS -DXUSE_MTSAFE_API"

COMPONENT_BUILD_ENV += SERVERMOD_SUBDIR="$(X11_SERVERMOD_SUBDIR)"

# The X server's mdb module (sources from Oracle's solaris-userland,
# sun-src/os/solaris/mdb, copied in by srcs/): built from the configured
# tree, installed with links for each server, as in solaris-userland.
MDB_SOURCE_DIR = $(SOURCE_DIR)/os/solaris/mdb
MDB_BUILD_DIR  = $(BUILD_DIR_64)/os/solaris/mdb
MDB_MODULE_DIR = /usr/lib/mdb/proc/$(MACH64)
MDB_SCRIPT_DIR = /usr/demo/Xserver/mdb
MDB_SCRIPTS = list_Xserver_clients \
	list_Xserver_devicegrab_client \
	list_Xserver_servergrab_client
MDB_MODULE_NAMES = Xephyr Xorg Xvfb
BUILT_MDB_MODULE = $(MDB_BUILD_DIR)/modules/Xserver.so
INSTALLED_MDB_LINKS = $(MDB_MODULE_NAMES:%=$(PROTO_DIR)$(MDB_MODULE_DIR)/%.so)
INSTALLED_MDB_MODULE = $(PROTO_DIR)$(MDB_MODULE_DIR)/Xserver.so
INSTALLED_MDB_README = $(PROTO_DIR)$(MDB_SCRIPT_DIR)/README
INSTALLED_MDB_SCRIPTS = $(MDB_SCRIPTS:%=$(PROTO_DIR)$(MDB_SCRIPT_DIR)/%)
INSTALLED_MDB_ALL = $(INSTALLED_MDB_MODULE) $(INSTALLED_MDB_LINKS) \
	$(INSTALLED_MDB_README) $(INSTALLED_MDB_SCRIPTS)
MDB_BUILD_ENV  = $(CONFIGURE_ENV) $(COMPONENT_BUILD_ENV)
MDB_BUILD_ENV += ARCHLIBSUBDIR="/$(MACH64)"
MDB_BUILD_ENV += top_builddir="$(BUILD_DIR_64)"
MDB_BUILD_ENV += top_srcdir="$(SOURCE_DIR)"

# The mdb rules run outside the per-bitness builds: give them BITS (CC,
# CFLAGS -m$(BITS)).
$(BUILT_MDB_MODULE) $(INSTALLED_MDB_ALL): BITS = 64

build: $(BUILT_MDB_MODULE)

$(BUILT_MDB_MODULE): $(BUILD_DIR_64)/.built
	$(RM) -r $(MDB_BUILD_DIR) ; $(MKDIR) $(MDB_BUILD_DIR)
	$(CP) -r $(MDB_SOURCE_DIR)/. $(MDB_BUILD_DIR)/
	cd $(MDB_BUILD_DIR)/modules && $(ENV) $(MDB_BUILD_ENV) $(MAKE) all

install: $(INSTALLED_MDB_ALL)

$(INSTALLED_MDB_MODULE): $(BUILT_MDB_MODULE) $(BUILD_DIR_64)/.installed
	$(MKDIR) $(PROTO_DIR)$(MDB_MODULE_DIR)
	$(INSTALL) -m 0555 $(BUILT_MDB_MODULE) $@

$(INSTALLED_MDB_LINKS): $(INSTALLED_MDB_MODULE)
	$(RM) $@
	$(SYMLINK) Xserver.so $@

$(INSTALLED_MDB_SCRIPTS): $(INSTALLED_MDB_MODULE)
	$(MKDIR) $(PROTO_DIR)$(MDB_SCRIPT_DIR)
	$(INSTALL) -m 0555 $(MDB_SOURCE_DIR)/scripts/$(@F) $@

$(INSTALLED_MDB_README): $(INSTALLED_MDB_MODULE)
	$(MKDIR) $(PROTO_DIR)$(MDB_SCRIPT_DIR)
	$(INSTALL) -m 0444 $(MDB_SOURCE_DIR)/README $@

# Build dependencies
REQUIRED_PACKAGES += x11/documentation/xorg-docs
REQUIRED_PACKAGES += x11/documentation/xorg-sgml-doctools
REQUIRED_PACKAGES += x11/header/x11-protocols
REQUIRED_PACKAGES += x11/font-util
REQUIRED_PACKAGES += x11/library/libxkbfile
REQUIRED_PACKAGES += x11/library/libxres
REQUIRED_PACKAGES += x11/library/xcb-util-cursor
REQUIRED_PACKAGES += x11/library/xcb-util-errors
REQUIRED_PACKAGES += x11/library/xtrans
REQUIRED_PACKAGES += system/header/header-audio
REQUIRED_PACKAGES += system/header/header-drm
REQUIRED_PACKAGES += developer/debug/mdb
REQUIRED_PACKAGES += developer/build/autoconf/xorg-macros

# Sustained dependencies
REQUIRED_PACKAGES += x11/library/libxfont
REQUIRED_PACKAGES += x11/library/libxv

# Auto-generated dependencies
REQUIRED_PACKAGES += SUNWcs
REQUIRED_PACKAGES += diagnostic/scanpci
REQUIRED_PACKAGES += library/graphics/pixman
REQUIRED_PACKAGES += service/hal
REQUIRED_PACKAGES += shell/ksh93
REQUIRED_PACKAGES += system/library
REQUIRED_PACKAGES += system/library/libdbus
REQUIRED_PACKAGES += system/library/math
REQUIRED_PACKAGES += x11/library/libdmx
REQUIRED_PACKAGES += x11/library/libdrm
REQUIRED_PACKAGES += x11/library/libx11
REQUIRED_PACKAGES += x11/library/libxau
REQUIRED_PACKAGES += x11/library/libxcb
REQUIRED_PACKAGES += x11/library/libxdmcp
REQUIRED_PACKAGES += x11/library/libxext
REQUIRED_PACKAGES += x11/library/libxfixes
REQUIRED_PACKAGES += x11/library/libxfont2
REQUIRED_PACKAGES += x11/library/libxi
REQUIRED_PACKAGES += x11/library/libxmu
REQUIRED_PACKAGES += x11/library/libxmuu
REQUIRED_PACKAGES += x11/library/libxpm
REQUIRED_PACKAGES += x11/library/libxrender
REQUIRED_PACKAGES += x11/library/libxshmfence
REQUIRED_PACKAGES += x11/library/toolkit/libxaw7
REQUIRED_PACKAGES += x11/library/toolkit/libxt
REQUIRED_PACKAGES += x11/library/xcb-util
REQUIRED_PACKAGES += x11/library/xcb-util-image
REQUIRED_PACKAGES += x11/library/xcb-util-keysyms
REQUIRED_PACKAGES += x11/library/xcb-util-renderutil
REQUIRED_PACKAGES += x11/library/xcb-util-wm
REQUIRED_PACKAGES += x11/library/libepoxy
REQUIRED_PACKAGES += x11/library/libxcvt
REQUIRED_PACKAGES += x11/library/mesa

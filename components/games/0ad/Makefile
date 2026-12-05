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

BUILD_STYLE=		justmake
USE_PARALLEL_BUILD=	yes
include ../../../make-rules/shared-macros.mk

COMPONENT_NAME=		0ad
COMPONENT_VERSION=	0.28.0
COMPONENT_SUMMARY=	0 A.D. - real-time strategy game of ancient warfare
COMPONENT_PROJECT_URL=	https://play0ad.com/
COMPONENT_SRC=		$(COMPONENT_NAME)-$(COMPONENT_VERSION)
COMPONENT_ARCHIVE=	$(COMPONENT_SRC)-unix-build.tar.xz
COMPONENT_ARCHIVE_HASH=	\
	sha256:27e217755ef76a922fe58dbf593d96e54b6ed2375d23f548c35619aa6bd5a42a
COMPONENT_ARCHIVE_URL=	https://releases.wildfiregames.com/$(COMPONENT_ARCHIVE)
COMPONENT_FMRI=		games/0ad
COMPONENT_CLASSIFICATION=	Applications/Games
COMPONENT_LICENSE=	GPL-2.0-or-later AND MIT AND ISC AND Zlib AND Apache-2.0 AND (WTFPL OR CC0-1.0)
COMPONENT_LICENSE_FILE=	0ad.license

# The engine has no SPARC support (source/lib/sysdep/arch).
BUILD_ARCH=		i386

include $(WS_MAKE_RULES)/common.mk


# The build scripts change files in the source tree (bundled libraries are
# unpacked and built in place), so work on a full copy.
CLONEY_ARGS=		CLONEY_MODE="copy"

ZEROAD_DATADIR=		$(USRSHAREDIR)/0ad
ZEROAD_LIBDIR=		$(USRLIBDIR64)/0ad

# The bundled helper scripts call "make", "tar" and "patch" and expect the
# GNU versions.
COMPONENT_BUILD_ENV +=	PATH="$(PATH.gnu)"
COMPONENT_BUILD_ENV +=	MAKE="$(GMAKE)"
COMPONENT_BUILD_ENV +=	TAR="$(GTAR)"
COMPONENT_BUILD_ENV +=	CC="$(CC)" CXX="$(CXX)"
# NVTT is built by CMake with absolute source paths, which end up in its
# assertion messages; map the build directory away.
ZEROAD_PREFIX_MAP=	-ffile-prefix-map=$(@D)/=
COMPONENT_BUILD_ENV +=	CFLAGS="$(CFLAGS) $(ZEROAD_PREFIX_MAP)"
COMPONENT_BUILD_ENV +=	CXXFLAGS="$(CXXFLAGS) $(ZEROAD_PREFIX_MAP)"
COMPONENT_BUILD_ENV +=	LDFLAGS="$(LDFLAGS)"

PREMAKE_OPTIONS +=	--with-system-premake5
PREMAKE_OPTIONS +=	--with-system-mozjs
PREMAKE_OPTIONS +=	--bindir=$(USRBINDIR)
PREMAKE_OPTIONS +=	--datadir=$(ZEROAD_DATADIR)
PREMAKE_OPTIONS +=	--libdir=$(ZEROAD_LIBDIR)

COMPONENT_PRE_BUILD_ACTION = \
	(cd $(@D)/libraries ; $(ENV) $(COMPONENT_BUILD_ENV) \
		./build-source-libs.sh --with-system-premake \
		--with-system-mozjs -j$(PARALLEL_JOBS)) && \
	(cd $(@D)/build/workspaces ; $(ENV) $(COMPONENT_BUILD_ENV) \
		./update-workspaces.sh $(PREMAKE_OPTIONS))

COMPONENT_BUILD_ARGS +=		-C build/workspaces/gcc
COMPONENT_BUILD_ARGS +=		config=release
COMPONENT_BUILD_ARGS +=		verbose=1

ZEROAD_LIBS=	libCollada.so libAtlasUI.so libnvcore.so libnvimage.so \
		libnvmath.so libnvtt.so

COMPONENT_INSTALL_ACTION = \
	$(INSTALL) -D -m 0555 $(@D)/binaries/system/pyrogenesis \
		$(PROTOUSRBINDIR)/pyrogenesis && \
	$(INSTALL) -D -m 0555 $(@D)/binaries/system/ActorEditor \
		$(PROTOUSRBINDIR)/0ad-actoreditor && \
	$(INSTALL) -D -m 0555 $(@D)/build/resources/0ad.sh \
		$(PROTOUSRBINDIR)/0ad && \
	$(MKDIR) $(PROTO_DIR)$(ZEROAD_LIBDIR) && \
	for l in $(ZEROAD_LIBS) ; do \
		$(INSTALL) -m 0555 $(@D)/binaries/system/$$l \
			$(PROTO_DIR)$(ZEROAD_LIBDIR)/$$l || exit 1 ; \
	done && \
	$(MKDIR) $(PROTO_DIR)$(ZEROAD_DATADIR)/l10n && \
	$(INSTALL) -m 0444 $(@D)/binaries/data/l10n/*.po \
		$(PROTO_DIR)$(ZEROAD_DATADIR)/l10n/ && \
	$(INSTALL) -D -m 0444 $(@D)/build/resources/0ad.desktop \
		$(PROTOUSRSHAREDIR)/applications/0ad.desktop && \
	$(INSTALL) -D -m 0444 $(@D)/build/resources/0ad.png \
		$(PROTOUSRSHAREDIR)/icons/hicolor/128x128/apps/0ad.png && \
	$(INSTALL) -D -m 0444 $(@D)/build/resources/0ad.appdata.xml \
		$(PROTOUSRSHAREDIR)/metainfo/0ad.appdata.xml

# The test runner needs the test data in binaries/data and the engine
# libraries next to it.  On a failed assertion the engine asks on stdin
# what to do, so give it no terminal to wait on.
# Expected without the game data (games/0ad-data): TestDapInterface and
# TestNetComms fail because mods/mod and mods/public are missing, and the
# map generator, globalscripts and component script suites skip themselves.
COMPONENT_TEST_DIR =		$(@D)/binaries/system
COMPONENT_TEST_ENV +=		LD_LIBRARY_PATH=$(@D)/binaries/system
COMPONENT_TEST_CMD =		./test
COMPONENT_TEST_ARGS =		--libdir $(@D)/binaries/system < /dev/null
COMPONENT_TEST_TARGETS =
COMPONENT_TEST_TRANSFORMS += \
	'-n' \
	'-e "s/^\(Running cxxtest tests ([0-9]* tests)\)\.*/\1/p"' \
	'-e "s/^\.*\(Skipping .*\)/\1/p"' \
	'-e "/^In .*:$$/p"' \
	'-e "/: Error: /p"' \
	'-e "/: Warning: /p"' \
	'-e "/^Failed /p"' \
	'-e "/^OK!/p"'

# The license file collects the engine's licenses and those of the
# third-party code linked into the binaries.
ZEROAD_LICENSE_FILES = \
	LICENSE.md license_gpl-2.0.txt license_mit.txt \
	source/third_party/jsonspirit/LICENSE.txt \
	source/third_party/tinygettext/LICENSE.md \
	source/third_party/vma/LICENSE.txt
ZEROAD_LICENSE_HEADERS = \
	source/third_party/encryption/pkcs5_pbkdf2.cpp \
	source/third_party/glad/src/gl.cpp \
	source/third_party/mikktspace/mikktspace.h \
	source/third_party/mongoose/mongoose.h

license-separator = \
	t="--- $(1) " ; \
	printf '%s%s\n\n' "$$t" "$$(printf '%*s' $$((75 - $${\#t})) '' | $(TR) ' ' '-')" ;

update-license-file: patch
	( \
		for f in $(ZEROAD_LICENSE_FILES) ; do \
			$(call license-separator,$$f) \
			$(CAT) $(SOURCE_DIR)/$$f ; printf '\n' ; \
		done ; \
		for f in $(ZEROAD_LICENSE_HEADERS) ; do \
			$(call license-separator,$$f) \
			$(GSED) -n -e '/Copyright\|SPDX-License/,/\*\/\|^$$/p' $(SOURCE_DIR)/$$f ; printf '\n' ; \
		done ; \
		$(call license-separator,FCollada (src/FCollada/Copyright.txt)) \
		$(GTAR) -xOJf $(SOURCE_DIR)/libraries/source/fcollada/fcollada-28209.tar.xz \
			fcollada-28209/src/FCollada/Copyright.txt ; \
		printf '\n' ; \
		$(call license-separator,NVTT (src/LICENSE)) \
		$(GTAR) -xOJf $(SOURCE_DIR)/libraries/source/nvtt/nvtt-28209.tar.xz \
			nvtt-28209/src/LICENSE ; \
	) | $(TR) -d '\r' > $(COMPONENT_DIR)/$(COMPONENT_LICENSE_FILE)

# Build dependencies
REQUIRED_PACKAGES += developer/boost
REQUIRED_PACKAGES += developer/build/cmake
REQUIRED_PACKAGES += developer/build/pkg-config
REQUIRED_PACKAGES += developer/build/premake5
REQUIRED_PACKAGES += runtime/python

# Auto-generated dependencies
REQUIRED_PACKAGES += $(GCC_RUNTIME_PKG)
REQUIRED_PACKAGES += $(GXX_RUNTIME_PKG)
REQUIRED_PACKAGES += $(ICU_LIBRARY_PKG)
REQUIRED_PACKAGES += developer/fmt
REQUIRED_PACKAGES += developer/icu
REQUIRED_PACKAGES += image/library/libpng16
REQUIRED_PACKAGES += library/audio/openal
REQUIRED_PACKAGES += library/desktop/mozjs-128
REQUIRED_PACKAGES += library/enet
REQUIRED_PACKAGES += library/gloox
REQUIRED_PACKAGES += library/graphics/wxwidgets-3
REQUIRED_PACKAGES += library/libvorbis
REQUIRED_PACKAGES += library/libxml2
REQUIRED_PACKAGES += library/miniupnpc
REQUIRED_PACKAGES += library/sdl2
REQUIRED_PACKAGES += library/security/libsodium
REQUIRED_PACKAGES += library/wxwidgets-32
REQUIRED_PACKAGES += library/zlib
REQUIRED_PACKAGES += shell/ksh93
REQUIRED_PACKAGES += system/library
REQUIRED_PACKAGES += system/library/freetype-2
REQUIRED_PACKAGES += system/library/math
REQUIRED_PACKAGES += web/curl
REQUIRED_PACKAGES += x11/library/libx11

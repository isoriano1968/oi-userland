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
BUILD_STYLE=		justmake

include ../../../make-rules/shared-macros.mk

COMPONENT_NAME=		xa
COMPONENT_VERSION=	2.4.1
COMPONENT_SUMMARY=	xa65 - portable two-pass cross-assembler for the 6502, 65C02 and 65816
COMPONENT_PROJECT_URL=	https://www.floodgap.com/retrotech/xa/
COMPONENT_SRC=		$(COMPONENT_NAME)-$(COMPONENT_VERSION)
COMPONENT_ARCHIVE=	$(COMPONENT_SRC).tar.gz
COMPONENT_ARCHIVE_HASH=	\
	sha256:63c12a6a32a8e364f34f049d8b2477f4656021418f08b8d6b462be0ed3be3ac3
COMPONENT_ARCHIVE_URL=	$(COMPONENT_PROJECT_URL)dists/$(COMPONENT_ARCHIVE)
COMPONENT_FMRI=		developer/xa65
COMPONENT_CLASSIFICATION=	Development/Other Languages
COMPONENT_LICENSE=	GPL-2.0-or-later
COMPONENT_LICENSE_FILE=	COPYING

include $(WS_MAKE_RULES)/common.mk

# No build paths in the binaries (debug info, __FILE__); make-rules have no global prefix map.
PREFIX_MAPS =	-ffile-prefix-map=$(WS_TOP)=.
PREFIX_MAPS +=	-ffile-prefix-map=$(SOURCE_DIR)=$(COMPONENT_SRC)
PREFIX_MAPS +=	-ffile-prefix-map=$(BUILD_DIR)=build
CFLAGS +=	$(PREFIX_MAPS)
CXXFLAGS +=	$(PREFIX_MAPS)

COMPONENT_PRE_BUILD_ACTION = ( $(CLONEY) $(SOURCE_DIR) $(@D) )

# The upstream Makefile uses DESTDIR as the prefix.
COMPONENT_BUILD_ARGS +=		CC="$(CC)"
COMPONENT_BUILD_ARGS +=		LD="$(CC)"
COMPONENT_BUILD_ARGS +=		CFLAGS="$(CFLAGS)"
COMPONENT_BUILD_ARGS +=		LDFLAGS="$(LDFLAGS)"
COMPONENT_INSTALL_ARGS =	$(COMPONENT_BUILD_ARGS)
COMPONENT_INSTALL_ARGS +=	DESTDIR=$(PROTO_DIR)$(USRDIR)
COMPONENT_INSTALL_ARGS +=	INSTALL=$(INSTALL)

COMPONENT_TEST_DIR =		$(@D)
COMPONENT_TEST_ARGS +=		$(COMPONENT_BUILD_ARGS)
COMPONENT_TEST_TARGETS =	test

# Keep the per-test results and the summary.
COMPONENT_TEST_TRANSFORMS += \
	'-n' \
	'-e "/ > PASSED/p"' \
	'-e "/FAIL/p"' \
	'-e "/ALL SELECTED TESTS/p"'

# Auto-generated dependencies
REQUIRED_PACKAGES += system/library

################################################################################
#
# receiver-games
#
################################################################################

RECEIVER_GAMES_VERSION = 1.0
RECEIVER_GAMES_SITE = $(BR2_EXTERNAL_RECEIVER_GAMES_PATH)/../apps/receiver-games
RECEIVER_GAMES_SITE_METHOD = local
RECEIVER_GAMES_LICENSE = MIT
RECEIVER_GAMES_LICENSE_FILES = README.md

define RECEIVER_GAMES_BUILD_CMDS
	$(TARGET_MAKE_ENV) $(MAKE) -C $(@D)/platform \
		CC="$(TARGET_CC)" \
		CFLAGS="$(TARGET_CFLAGS) -std=c99 -D_DEFAULT_SOURCE -Wall -Wextra -Werror"
endef

define RECEIVER_GAMES_INSTALL_TARGET_CMDS
	$(INSTALL) -D -m 0755 $(@D)/platform/receiver-games \
		$(TARGET_DIR)/usr/bin/receiver-games
endef

$(eval $(generic-package))

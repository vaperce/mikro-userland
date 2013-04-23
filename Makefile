# Makefile

-include Makefile.rules

SUBDIRS	= loopd/

include Makefile.subdirs

Makefile.rules:
	./configure

# EOF

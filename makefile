include makefile.inc

NOW = $(shell date +"%Y-%m-%d(%H:%M:%S %z)")

# Extra destination directories
PKGDIR = ./output/$(MACHINE)/pkg/

# helper functions - used in multiple targets
define install_to
	$(INSTALL) -D -p -m 0644 odl/tr181-qos.odl $(1)/etc/amx/tr181-qos/tr181-qos.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-classification.odl $(1)/etc/amx/tr181-qos/tr181-qos-classification.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-classification-mibs.odl $(1)/etc/amx/tr181-qos/tr181-qos-classification-mibs.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-queue.odl $(1)/etc/amx/tr181-qos/tr181-qos-queue.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-queuestats.odl $(1)/etc/amx/tr181-qos/tr181-qos-queuestats.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-shaper.odl $(1)/etc/amx/tr181-qos/tr181-qos-shaper.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos_definition.odl $(1)/etc/amx/tr181-qos/tr181-qos_definition.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos_defaults.odl $(1)/etc/amx/tr181-qos/tr181-qos_defaults.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-scheduler.odl $(1)/etc/amx/tr181-qos/tr181-qos-scheduler.odl
	$(INSTALL) -D -p -m 0644 odl/tr181-qos-node.odl $(1)/etc/amx/tr181-qos/tr181-qos-node.odl
	$(INSTALL) -D -p -m 0660 acl/admin/$(COMPONENT).json $(1)$(ACLDIR)/admin/$(COMPONENT).json
	$(INSTALL) -D -p -m 0644 output/$(MACHINE)/object/tr181-qos.so $(1)/usr/lib/amx/tr181-qos/tr181-qos.so
	$(INSTALL) -d -m 0755 $(1)$(BINDIR)
	$(INSTALL) -D -p -m 0755 scripts/tr181-qos.sh $(1)$(INITDIR)/$(COMPONENT)
endef

define create_changelog
	@$(ECHO) "Update changelog"
	mv CHANGELOG.md CHANGELOG.md.bak
	head -n 9 CHANGELOG.md.bak > CHANGELOG.md
	$(ECHO) "" >> CHANGELOG.md
	$(ECHO) "## Release $(VERSION) - $(NOW)" >> CHANGELOG.md
	$(ECHO) "" >> CHANGELOG.md
	$(GIT) log --pretty=format:"- %s" $$($(GIT) describe --tags | grep -v "merge" | cut -d'-' -f1)..HEAD  >> CHANGELOG.md
	$(ECHO) "" >> CHANGELOG.md
	tail -n +10 CHANGELOG.md.bak >> CHANGELOG.md
	rm CHANGELOG.md.bak
endef

# targets
all:
	$(MAKE) -C src all

clean:
	$(MAKE) -C src clean
	$(MAKE) -C test clean

install: all
	$(call install_to,$(DEST))
	ln -sfr $(DEST)$(BINDIR)/amxrt $(DEST)$(BINDIR)/tr181-qos

package: all
	$(call install_to,$(PKGDIR))
	cd $(PKGDIR) && $(TAR) -czvf ../$(COMPONENT)-$(VERSION).tar.gz .
	cp $(PKGDIR)../$(COMPONENT)-$(VERSION).tar.gz .
	make -C packages

changelog:
	$(call create_changelog)

doc:
	$(eval ODLFILES += odl/tr181-qos.odl)
	$(eval ODLFILES += odl/tr181-qos-classification.odl)
	$(eval ODLFILES += odl/tr181-qos-classification-mibs.odl)
	$(eval ODLFILES += odl/tr181-qos-queue.odl)
	$(eval ODLFILES += odl/tr181-qos-queuestats.odl)
	$(eval ODLFILES += odl/tr181-qos-shaper.odl)
	$(eval ODLFILES += odl/tr181-qos_definition.odl)
	$(eval ODLFILES += odl/tr181-qos_defaults.odl)
	$(eval ODLFILES += odl/tr181-qos-scheduler.odl)
	$(eval ODLFILES += odl/tr181-qos-node.odl)

	mkdir -p output/xml
	mkdir -p output/html
	amxo-cg -Gxml,output/xml/$(COMPONENT).xml $(or $(ODLFILES), "")
	amxo-xml-to -x html -o output-dir=output/html -o title="$(COMPONENT)" -o version=$(VERSION) -o sub-title="Datamodel reference" output/xml/*.xml

test:
	$(MAKE) -C test run
	$(MAKE) -C test coverage

.PHONY: all clean changelog install package doc test
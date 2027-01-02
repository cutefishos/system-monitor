// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include "applicationlookup.h"

#include "base/application_registry.h"

using namespace cutefish;

static std::optional<DesktopApplication> describe(const std::shared_ptr<const base::DesktopEntry>& entry)
{
    if (!entry)
        return std::nullopt;
    return DesktopApplication{entry->id, entry->name, entry->icon, entry->noDisplay, entry->hidden};
}

ApplicationLookup applicationLookup(const base::ApplicationRegistry& registry)
{
    ApplicationLookup lookup;
    lookup.resolve = [&registry](const std::string& name, const std::string& program) {
        return describe(registry.resolveWindow(name, {}, program, name));
    };
    lookup.byId = [&registry](const std::string& id) {
        const auto entry = registry.byId(id);
        // A browser may move itself to a scope named after a NoDisplay
        // duplicate of the entry it was launched from.
        if (entry && entry->noDisplay && !entry->exec.empty()) {
            for (const auto& listed : registry.applications()) {
                if (listed->exec == entry->exec)
                    return describe(listed);
            }
        }
        return describe(entry);
    };
    return lookup;
}

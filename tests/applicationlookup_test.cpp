// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include "applicationlookup.h"
#include "testsupport.h"

#include "base/application_registry.h"

TEST(ApplicationLookupTest, HiddenDuplicateIsTheListedEntry)
{
    TemporaryDirectory directory;
    const std::string browser = "[Desktop Entry]\nType=Application\nName=Browser\nExec=/bin/sh %U\n";
    ASSERT_TRUE(writeFile(directory.path() + "/browser.desktop", browser));
    ASSERT_TRUE(writeFile(directory.path() + "/org.example.Browser.desktop", browser + "NoDisplay=true\n"));
    ASSERT_TRUE(writeFile(directory.path() + "/handler.desktop",
                          "[Desktop Entry]\nType=Application\nName=Handler\nExec=/bin/sh --handle %u\nNoDisplay=true\n"));

    base::EventLoop loop;
    const auto registry = base::ApplicationRegistry::create(loop, {directory.path()});
    ASSERT_TRUE(runUntil([&] { return !registry->isLoading(); }));
    ASSERT_EQ(registry->entries().size(), 3u);

    const ApplicationLookup lookup = applicationLookup(*registry);
    const auto duplicate = lookup.byId("org.example.Browser");
    ASSERT_TRUE(duplicate);
    EXPECT_EQ(duplicate->id, "browser");
    EXPECT_FALSE(duplicate->noDisplay);

    // A handler runs the same program with other arguments and stays hidden.
    const auto handler = lookup.byId("handler");
    ASSERT_TRUE(handler);
    EXPECT_EQ(handler->id, "handler");
    EXPECT_TRUE(handler->noDisplay);
    EXPECT_FALSE(lookup.byId("missing"));
}

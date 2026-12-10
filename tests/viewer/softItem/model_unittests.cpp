/*
 * softItem model unit tests
 * trwoods, 11/15/2026
 */
#include <gtest/gtest.h>
#include <string>
#include <vector>

#include "softItem.h"

namespace {

TEST(SoftItemModel, softItem_default_constructor)
{
    softItem newSoftItem;

    EXPECT_EQ(0, newSoftItem.getID());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getName());
    EXPECT_EQ(0, newSoftItem.getVersion());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getURL());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getLicense());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getCategory());
    EXPECT_EQ(false, newSoftItem.isActive());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getEditDate());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getEditTime());
    EXPECT_EQ(std::string("N/A"), newSoftItem.getEditBuilder());
}

TEST(SoftItemModel, softItem_setID)
{
    softItem newSoftItem;

    newSoftItem.setID(10);
    EXPECT_EQ(10, newSoftItem.getID());
}

TEST(SoftItemModel, softItem_setName)
{
    softItem newSoftItem;

    newSoftItem.setName("test string");
    EXPECT_EQ(std::string("test string"), newSoftItem.getName());
}

TEST(SoftItemModel, softItem_setVersion)
{
    softItem newSoftItem;

    newSoftItem.setVersion(10);
    EXPECT_EQ(10, newSoftItem.getVersion());
}

TEST(SoftItemModel, softItem_setURL)
{
    softItem newSoftItem;

    newSoftItem.setURL("test string");
    EXPECT_EQ(std::string("test string"), newSoftItem.getURL());
}

TEST(SoftItemModel, softItem_setLicense)
{
    softItem newSoftItem;

    newSoftItem.setLicense("test string");
    EXPECT_EQ(std::string("test string"), newSoftItem.getLicense());
}

TEST(SoftItemModel, softItem_setCategory)
{
    softItem newSoftItem;

    newSoftItem.setCategory("test string");
    EXPECT_EQ(std::string("test string"), newSoftItem.getCategory());
}

TEST(SoftItemModel, softItem_Notes)
{
    softItem newSoftItem;

    EXPECT_EQ(true, newSoftItem.areNoNotes());

    newSoftItem.addNote("test string");
    EXPECT_EQ(std::string("test string"), newSoftItem.getLastNote());
    EXPECT_EQ(std::string("test string"), newSoftItem.getFirstNote());

    newSoftItem.addNote("other string");
    EXPECT_EQ(std::string("other string"), newSoftItem.getLastNote());
    EXPECT_EQ(std::string("test string"), newSoftItem.getFirstNote());

    std::vector<std::string>::iterator it = newSoftItem.getNoteIterator();
    EXPECT_EQ(*it, newSoftItem.getFirstNote());

    newSoftItem.resetNotes();
    EXPECT_EQ(true, newSoftItem.areNoNotes());
}

TEST(SoftItemModel, softItem_setStatus)
{
    softItem newSoftItem;

    newSoftItem.setCategory("test string");
    EXPECT_EQ(std::string("test string"), newSoftItem.getCategory());
}

TEST(SoftItemModel, softItem_EditInfo)
{
    softItem newSoftItem;

    newSoftItem.setEditDate("March 14, 2005");
    newSoftItem.setEditTime("20:12");
    newSoftItem.setEditBuilder("Troy");
    EXPECT_EQ(std::string("March 14, 2005"), newSoftItem.getEditDate());
    EXPECT_EQ(std::string("20:12"), newSoftItem.getEditTime());
    EXPECT_EQ(std::string("Troy"), newSoftItem.getEditBuilder());
}
}

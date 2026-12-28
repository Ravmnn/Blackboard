#pragma once

#include <expected>
#include <filesystem>

#include <blackboard/app/editor/document.hpp>




namespace bb::editor
{




class DocumentFile
{
public:
    enum class Error
    {
        Io,
        InvalidFormat,
        UnsupportedVersion
    };


    [[nodiscard]] static std::expected<void, Error> save(const Document& document, const std::filesystem::path& path);
    [[nodiscard]] static std::expected<Document, Error> load(const std::filesystem::path& path);
};




}

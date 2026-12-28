#include <blackboard/app/editor/editor.hpp>

#include <utility>

#include <portable-file-dialogs.h>

#include <blackboard/debug/logger.hpp>




using bb::editor::Editor;




namespace
{

const std::vector<std::string> DocumentFilters = { "Blackboard Documents", "*.bbrd", "All Files", "*" };

}




void Editor::save_document()
{
    if (document_file_)
        save_document_to(*document_file_);
    else
        save_document_as();
}


void Editor::save_document_as()
{
    const auto suggested_file = document_file_ ? document_file_->string() : "Untitled.bbrd";
    const auto file = pfd::save_file("Save Document As", suggested_file, DocumentFilters).result();

    if (!file.empty())
        save_document_to(file);
}


void Editor::save_document_to(std::filesystem::path path)
{
    const auto result = DocumentFile::save(document_, path);
    if (!result)
    {
        show_document_file_error("Could Not Save Document", path, result.error());
        return;
    }

    document_file_ = std::move(path);
    history_.mark_saved();
}




void Editor::open_document()
{
    const auto files = pfd::open_file("Open Document", "", DocumentFilters).result();
    if (files.empty())
        return;

    std::filesystem::path path(files.front());
    auto document = DocumentFile::load(path);
    if (!document)
    {
        show_document_file_error("Could Not Open Document", path, document.error());
        return;
    }

    replace_document(std::move(*document), std::move(path));
}


void Editor::new_document() noexcept
{
    replace_document({ }, std::nullopt);
}


bool Editor::has_document_changed() const noexcept
{
    return !document_file_ || !history_.is_at_saved_position();
}


void Editor::replace_document(Document document, std::optional<std::filesystem::path> path) noexcept
{
    // Tools may still have a pending release or retain pointers into the mesh cache.
    draw_environment.brush.disable();
    draw_environment.brush.clear_stroke();
    draw_environment.eraser.disable();
    selection_environment.selection.disable();
    for (const auto& entry : document_.strokes())
        discard_stroke_mesh(entry.id);

    history_.clear();
    document_ = std::move(document);
    for (const auto& entry : document_.strokes())
        cache_stroke_mesh(entry);

    document_file_ = std::move(path);
    if (document_file_)
        history_.mark_saved();

    draw_environment.set_current_tool(draw_environment.brush);
    last_tool_ = nullptr;
    vanish_animations_.clear();
    palette = Palette(DefaultPaletteColor);
    canvas().camera.reset_view();
    set_current_environment(draw_environment);
}




void Editor::show_document_file_error(const char* title, const std::filesystem::path& path, DocumentFile::Error error)
{
    const char* reason = "The file could not be read or written.";
    switch (error)
    {
    case DocumentFile::Error::Io:
        break;
    case DocumentFile::Error::InvalidFormat:
        reason = "The document data is invalid.";
        break;
    case DocumentFile::Error::UnsupportedVersion:
        reason = "This version of the Blackboard document format is not supported.";
        break;
    }

    const auto message = path.string() + "\n" + reason;
    debug::Logger::warning(std::string(title) + ": " + message);
    pfd::message(title, message, pfd::choice::ok, pfd::icon::error).result();
}

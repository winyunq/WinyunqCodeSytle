#pragma once

#include "Internal/NativeProject.h"

#include <json.hpp>
#include <memory>
#include <optional>
#include <pugixml.hpp>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace WinyunqCodeSytle::Internal
{
struct Symbol
{
    std::string Id;
    std::string Name;
    std::string Kind;
    std::string Signature;
    std::shared_ptr<pugi::xml_document> Document;
    pugi::xml_node Node;
};

struct SourceLocation
{
    fs::path Path;
    unsigned Line;
};

struct SourceDefinition
{
    SourceLocation Location;
    unsigned EndLine;
    std::string Code;
    std::size_t ByteOffset;
};

struct TypeMember
{
    std::string Name;
    std::string Kind;
    std::string Access;
};

struct SourceEdit
{
    fs::path Path;
    std::string Before;
    std::string After;
    bool Create = false;
};

struct SourceChange
{
    std::string Removed;
    std::string Added;
};

struct FunctionEdit
{
    std::vector<SourceEdit> Edits;
    bool AddsParameters = false;
    std::vector<std::string> WithdrawParameters;
    nlohmann::json Review;
};

struct DeleteReference
{
    fs::path File;
    unsigned Line;
    std::string Symbol;
    bool operator==(const DeleteReference& other) const
    {
        return File == other.File && Line == other.Line && Symbol == other.Symbol;
    }
};

struct SymbolDeletion
{
    std::vector<SourceEdit> Edits;
    std::vector<DeleteReference> References;
};

enum class SymbolDomain
{
    Any,
    Type,
    Function,
    Definition
};

// Read internal helpers
std::vector<Symbol> FindSymbols(std::string_view name, SymbolDomain domain = SymbolDomain::Any);
Symbol SelectSymbol(std::string_view name);
std::optional<Symbol> FindFileSymbol(std::string_view target);
Symbol SelectDocumentTarget(std::string_view target);
SourceLocation DeclarationLocation(const Symbol& symbol);
std::vector<nlohmann::json> ReadCppDeclarations(const fs::path& unit, const std::string& name,
                                                const std::string* replacement = nullptr);
nlohmann::json FindCppDeclaration(const std::vector<nlohmann::json>& ast, const Symbol& symbol,
                                  const SourceLocation& location, std::string_view source, bool definition = false);
std::string ReadDeclaration(const Symbol& symbol);
SourceDefinition ReadDefinition(const Symbol& symbol);
nlohmann::json ReadDocumentation(const Symbol& symbol);
std::vector<TypeMember> ReadTypeMembers(const Symbol& symbol);

// Write internal helpers
std::string CompactSource(std::string_view source);
std::string_view FindFunctionBody(std::string_view definition, std::string_view name);
std::size_t FindLeadingPropertyAnnotation(std::string_view beforeDeclaration);
std::vector<SourceChange> SourceChanges(const SourceEdit& edit);
SourceEdit EditSource(const fs::path& path, std::string_view oldCode, std::string_view newCode);
void ApplySourceEdit(const SourceEdit& edit, const std::string& plan);

std::pair<std::size_t, std::size_t> DocumentationRange(const std::string& source, std::size_t declaration);
SourceEdit EditDocumentation(const Symbol& symbol, std::string_view comment);
SourceEdit EditDocumentation(const SourceLocation& location, std::string_view comment);
SourceEdit EditDocumentation(const SourceLocation& location, const Symbol& symbol, const nlohmann::json& fields);
SourceEdit RemoveParameterComments(const SourceLocation& location, const Symbol& symbol,
                                     const std::vector<std::string>& names);

FunctionEdit EditFunctionSignature(const Symbol& symbol, const nlohmann::json& signature);
SourceEdit EditFunctionBody(const Symbol& symbol, const std::string& body);
SourceEdit AddMember(const Symbol& symbol, const std::string& declaration);

// Delete internal helpers
SourceEdit DeleteCodeFragment(const fs::path& path, std::string_view code);
SourceEdit DeleteDocumentation(const Symbol& symbol);
SymbolDeletion PreviewSymbolDeletion(const std::vector<Symbol>& symbols);

// Configure internal helpers
const nlohmann::json& ActiveProfile();
void SetActiveProfile(const nlohmann::json* profile);
nlohmann::json GenerateWebsiteJson(const std::string& audience, bool publish = false);
nlohmann::json PublishWebsiteJson(const fs::path& output, const std::string& branch,
                                  const std::string& remoteName = "origin");
bool Published(pugi::xml_node node);

// Shared JSON serialization helper for applied edits
nlohmann::json ApplyAndFormatEdits(const std::vector<SourceEdit>& edits);
}

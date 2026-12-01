#include "SyntaxHighlighter.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

bool
HasSpan(const std::string& text, const std::vector<SyntaxSpan>& spans,
	SyntaxKind kind, const std::string& expected) {
	for (const SyntaxSpan& span : spans) {
		if (span.kind == kind && text.substr(span.start, span.length) == expected)
			return true;
	}
	return false;
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
ExpectSpan(const std::string& text, const std::vector<SyntaxSpan>& spans,
	SyntaxKind kind, const std::string& expected) {
	if (HasSpan(text, spans, kind, expected))
		return;
	std::cerr << "Missing highlighted token: " << expected << '\n';
	std::exit(EXIT_FAILURE);
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
ExpectNoSpan(const std::string& text, const std::vector<SyntaxSpan>& spans,
	SyntaxKind kind, const std::string& unexpected) {
	if (!HasSpan(text, spans, kind, unexpected))
		return;
	std::cerr << "Unexpected highlighted token: " << unexpected << '\n';
	std::exit(EXIT_FAILURE);
}
//---------------------------------------------------------------------------------------------------------------------------------//


} // namespace


int
main() {
	const std::string html
		= "<div class=\"hero\">Hello &amp;<!-- note --></div>";
	std::vector<SyntaxSpan> htmlSpans
		= BuildSyntaxSpans(html, SyntaxLanguage::Html);
	ExpectSpan(html, htmlSpans, SyntaxKind::Tag, "div");
	ExpectSpan(html, htmlSpans, SyntaxKind::MarkupDelimiter, "<");
	ExpectSpan(html, htmlSpans, SyntaxKind::MarkupDelimiter, ">");
	ExpectSpan(html, htmlSpans, SyntaxKind::Attribute, "class");
	ExpectSpan(html, htmlSpans, SyntaxKind::String, "\"hero\"");
	ExpectSpan(html, htmlSpans, SyntaxKind::Entity, "&amp;");
	ExpectSpan(html, htmlSpans, SyntaxKind::Comment, "<!-- note -->");

	const std::string php
		= "<?php $name = \"Globe\"; if ($name) { echo 42; } // note\n?>";
	std::vector<SyntaxSpan> phpSpans
		= BuildSyntaxSpans(php, SyntaxLanguage::Php);
	ExpectSpan(php, phpSpans, SyntaxKind::Keyword, "<?php");
	ExpectSpan(php, phpSpans, SyntaxKind::Variable, "$name");
	ExpectSpan(php, phpSpans, SyntaxKind::String, "\"Globe\"");
	ExpectSpan(php, phpSpans, SyntaxKind::Keyword, "if");
	ExpectSpan(php, phpSpans, SyntaxKind::Keyword, "echo");
	ExpectSpan(php, phpSpans, SyntaxKind::Number, "42");
	ExpectSpan(php, phpSpans, SyntaxKind::Comment, "// note");

	const std::string embedded
		= "<main><?PHP /* unfinished comment";
	std::vector<SyntaxSpan> embeddedSpans
		= BuildSyntaxSpans(embedded, SyntaxLanguage::Php);
	ExpectSpan(embedded, embeddedSpans, SyntaxKind::Tag, "main");
	ExpectSpan(embedded, embeddedSpans, SyntaxKind::Keyword, "<?PHP");
	ExpectSpan(embedded, embeddedSpans, SyntaxKind::Comment,
		"/* unfinished comment");

	const std::string unfinishedHtml = "<a title=\"unfinished";
	std::vector<SyntaxSpan> unfinishedHtmlSpans
		= BuildSyntaxSpans(unfinishedHtml, SyntaxLanguage::Html);
	ExpectSpan(unfinishedHtml, unfinishedHtmlSpans, SyntaxKind::Tag, "a");
	ExpectSpan(unfinishedHtml, unfinishedHtmlSpans, SyntaxKind::Attribute,
		"title");
	ExpectSpan(unfinishedHtml, unfinishedHtmlSpans, SyntaxKind::String,
		"\"unfinished");

	const std::string rdef
		= "resource app_signature \"application/x-vnd.Sikosis-Showreel\";\n"
		"resource app_version {\n"
		"\tmajor = 0,\n"
		"\tmiddle = 1,\n"
		"\tminor = 8,\n"
		"\tvariety = B_APPV_DEVELOPMENT,\n"
		"\tinternal = 0,\n"
		"\tshort_info = \"Showreel v0.18\",\n"
		"\tlong_info = \"Showreel v0.18 - play source code like a slideshow\"\n"
		"}; // application metadata\n";
	std::vector<SyntaxSpan> rdefSpans
		= BuildSyntaxSpans(rdef, SyntaxLanguage::Rdef);
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Keyword, "resource");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Attribute, "app_signature");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Attribute, "major");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Attribute, "short_info");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Keyword,
		"B_APPV_DEVELOPMENT");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::String,
		"\"application/x-vnd.Sikosis-Showreel\"");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::String, "\"Showreel v0.18\"");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Number, "8");
	ExpectSpan(rdef, rdefSpans, SyntaxKind::Comment,
		"// application metadata");

	const std::string header
		= "#ifndef EDITOR_WINDOW_H\n"
		"#define EDITOR_WINDOW_H\n"
		"#include <Window.h>\n\n"
		"class EditorWindow : public BWindow {\n"
		"public:\n"
		"\texplicit EditorWindow(const char* title);\n"
		"\tbool Open(int32 count = 42); // opens a document\n"
		"};\n\n"
		"#endif\n";
	std::vector<SyntaxSpan> headerSpans
		= BuildSyntaxSpans(header, SyntaxLanguage::Cpp);
	ExpectSpan(header, headerSpans, SyntaxKind::Preprocessor, "#ifndef");
	ExpectSpan(header, headerSpans, SyntaxKind::Entity, "EDITOR_WINDOW_H");
	ExpectSpan(header, headerSpans, SyntaxKind::Preprocessor, "#include");
	ExpectSpan(header, headerSpans, SyntaxKind::String, "<Window.h>");
	ExpectSpan(header, headerSpans, SyntaxKind::Keyword, "class");
	ExpectSpan(header, headerSpans, SyntaxKind::Keyword, "public");
	ExpectSpan(header, headerSpans, SyntaxKind::Type, "EditorWindow");
	ExpectSpan(header, headerSpans, SyntaxKind::Type, "BWindow");
	ExpectSpan(header, headerSpans, SyntaxKind::Keyword, "const");
	ExpectSpan(header, headerSpans, SyntaxKind::Type, "int32");
	ExpectSpan(header, headerSpans, SyntaxKind::Function, "Open");
	ExpectSpan(header, headerSpans, SyntaxKind::Number, "42");
	ExpectSpan(header, headerSpans, SyntaxKind::Comment,
		"// opens a document");

	const std::string makefile
		= "CXX ?= g++\n"
		"CXXFLAGS += -std=c++17\n"
		"SOURCES := $(wildcard src/*.cpp)\n"
		".PHONY: all clean\n"
		"all: $(SOURCES)\n"
		"\t$(CXX) $(CXXFLAGS) -o $@ $^\n"
		"ifeq ($(DEBUG),1)\n"
		"CXXFLAGS += -g\n"
		"endif\n"
		"clean:\n"
		"\trm -rf \"$(BUILD_DIR)\" # remove build output\n";
	std::vector<SyntaxSpan> makefileSpans
		= BuildSyntaxSpans(makefile, SyntaxLanguage::Makefile);
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Variable, "CXX");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Keyword, "?=");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Variable, "CXXFLAGS");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Keyword, "+=");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Variable,
		"$(wildcard src/*.cpp)");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Preprocessor, ".PHONY");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Function, "all");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Variable, "$(SOURCES)");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Variable, "$@");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Variable, "$^");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Keyword, "ifeq");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Number, "1");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::String,
		"\"$(BUILD_DIR)\"");
	ExpectSpan(makefile, makefileSpans, SyntaxKind::Comment,
		"# remove build output");

	const std::string markdown
		= "# Globe Markdown\n\n"
		"> A quoted **statement** with [a link](https://example.com).\n"
		"- An *emphasised* item with `inline code`\n"
		"1. An ordered item\n\n"
		"```cpp\n"
		"int main();\n"
		"```\n"
		"<!-- hidden note -->\n";
	std::vector<SyntaxSpan> markdownSpans
		= BuildSyntaxSpans(markdown, SyntaxLanguage::Markdown);
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Preprocessor, "#");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Tag, "Globe Markdown");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::MarkupDelimiter, ">");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Keyword, "statement");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Attribute, "a link");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Entity,
		"https://example.com");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Type, "emphasised");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::String, "`inline code`");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Keyword, "1.");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Preprocessor, "```cpp");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::String, "int main();");
	ExpectSpan(markdown, markdownSpans, SyntaxKind::Comment,
		"<!-- hidden note -->");

	const std::string extendedMarkdown
		= "Setext heading\n"
		  "==============\n\n"
		  "Another heading\n"
		  "---\n\n"
		  "* * *\n"
		  "    indented code\n"
		  "> 1. - Nested **strong and _emphasis_**\n\n"
		  "````cpp\n"
		  "```\n"
		  "code remains fenced\n"
		  "````\n\n"
		  "<!-- first line\n"
		  "continued --> after\n"
		  "[guide]: https://example.com/guide \"Guide\"\n"
		  "Read [the **guide**][guide] and ![logo][].\n"
		  "Nested **strong and *emphasis*** but * not emphasis *.\n"
		  "Escaped \\*marker\\*, &copy;, &#169;, and ``code with ` tick``.\n"
		  "Visit [the site](https://example.com \"Site\").\n"
		  "snake_case_name <https://example.com> <mail@example.com>\n"
		  "<section class=\"note\">\n"
		  "HTML block content\n"
		  "</section>\n";
	std::vector<SyntaxSpan> extendedMarkdownSpans
		= BuildSyntaxSpans(extendedMarkdown, SyntaxLanguage::Markdown);
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Tag,
		"Setext heading");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans,
		SyntaxKind::Preprocessor, "==============");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Tag,
		"Another heading");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans,
		SyntaxKind::Preprocessor, "* * *");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::String,
		"indented code");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans,
		SyntaxKind::MarkupDelimiter, ">");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Keyword,
		"1.");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Keyword,
		"strong and _emphasis_");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Type,
		"emphasis");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans,
		SyntaxKind::Preprocessor, "````cpp");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::String,
		"```");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Comment,
		"<!-- first line");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Comment,
		"continued -->");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Attribute,
		"guide");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Entity,
		"https://example.com/guide");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::String,
		"\"Guide\"");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Attribute,
		"the **guide**");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Keyword,
		"guide");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Attribute,
		"logo");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Keyword,
		"strong and *emphasis*");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Type,
		"emphasis");
	ExpectNoSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Type,
		" not emphasis ");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Entity,
		"\\*");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Entity,
		"&copy;");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Entity,
		"&#169;");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::String,
		"``code with ` tick``");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::String,
		"\"Site\"");
	ExpectNoSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Type,
		"case");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Entity,
		"<https://example.com>");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Entity,
		"<mail@example.com>");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Tag,
		"section");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::Attribute,
		"class");
	ExpectSpan(extendedMarkdown, extendedMarkdownSpans, SyntaxKind::String,
		"\"note\"");

	if (!BuildSyntaxSpans(html, SyntaxLanguage::PlainText).empty()) {
		std::cerr << "Plain text unexpectedly produced highlighted spans\n";
		return EXIT_FAILURE;
	}

	std::cout << "Syntax highlighter tests passed\n";
	return EXIT_SUCCESS;
}
//---------------------------------------------------------------------------------------------------------------------------------//


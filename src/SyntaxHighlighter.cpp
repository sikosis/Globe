#include "SyntaxHighlighter.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <unordered_set>

namespace {

bool
IsIdentifierStart(char character) {
	unsigned char value = static_cast<unsigned char>(character);
	return std::isalpha(value) || character == '_';
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsIdentifierCharacter(char character) {
	unsigned char value = static_cast<unsigned char>(character);
	return std::isalnum(value) || character == '_';
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsHtmlNameCharacter(char character) {
	return IsIdentifierCharacter(character) || character == '-'
		|| character == ':';
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
StartsWith(const std::string& text, std::size_t offset, const char* value) {
	std::size_t length = std::strlen(value);
	return offset + length <= text.size()
		&& text.compare(offset, length, value) == 0;
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
AddSpan(std::vector<SyntaxSpan>& spans, std::size_t start,
	std::size_t end, SyntaxKind kind) {
	if (end > start)
		spans.push_back({start, end - start, kind});
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsPhpKeyword(const std::string& word) {
	static const std::unordered_set<std::string> keywords = {
		"abstract", "and", "array", "as", "break", "callable", "case",
		"catch", "class", "clone", "const", "continue", "declare",
		"default", "do", "echo", "else", "elseif", "empty", "enddeclare",
		"endfor", "endforeach", "endif", "endswitch", "endwhile", "enum",
		"eval", "exit", "extends", "final", "finally", "fn", "for",
		"foreach", "function", "global", "goto", "if", "implements",
		"include", "include_once", "instanceof", "insteadof", "interface",
		"isset", "list", "match", "namespace", "new", "or", "print",
		"private", "protected", "public", "readonly", "require",
		"require_once", "return", "static", "switch", "throw", "trait",
		"try", "unset", "use", "var", "while", "xor", "yield", "true",
		"false", "null"
	};
	return keywords.find(word) != keywords.end();
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsRdefKeyword(const std::string& word) {
	static const std::unordered_set<std::string> keywords = {
		"archive", "array", "enum", "false", "import", "message",
		"resource", "true"
	};
	return keywords.find(word) != keywords.end()
		|| (word.size() > 2 && word[0] == 'B' && word[1] == '_');
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsCppKeyword(const std::string& word) {
	static const std::unordered_set<std::string> keywords = {
		"alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand",
		"bitor", "bool", "break", "case", "catch", "char", "char8_t",
		"char16_t", "char32_t", "class", "compl", "concept", "const",
		"consteval", "constexpr", "constinit", "const_cast", "continue",
		"co_await", "co_return", "co_yield", "decltype", "default",
		"delete", "do", "double", "dynamic_cast", "else", "enum",
		"explicit", "export", "extern", "false", "float", "for", "friend",
		"goto", "if", "inline", "int", "long", "mutable", "namespace",
		"new", "noexcept", "not", "not_eq", "nullptr", "operator", "or",
		"or_eq", "private", "protected", "public", "register",
		"reinterpret_cast", "requires", "return", "short", "signed",
		"sizeof", "static", "static_assert", "static_cast", "struct",
		"switch", "template", "this", "thread_local", "throw", "true",
		"try", "typedef", "typeid", "typename", "union", "unsigned",
		"using", "virtual", "void", "volatile", "wchar_t", "while", "xor",
		"xor_eq"
	};
	return keywords.find(word) != keywords.end();
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsCppType(const std::string& word) {
	static const std::unordered_set<std::string> types = {
		"bool", "char", "char8_t", "char16_t", "char32_t", "double",
		"float", "int", "long", "short", "signed", "unsigned", "void",
		"wchar_t", "auto", "size_t", "ssize_t", "ptrdiff_t", "int8",
		"int16", "int32", "int64", "uint8", "uint16", "uint32", "uint64",
		"off_t", "status_t", "bigtime_t"
	};
	return types.find(word) != types.end();
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsCppConstant(const std::string& word) {
	bool hasLetter = false;
	for (char character : word) {
		if (std::islower(static_cast<unsigned char>(character)))
			return false;
		if (std::isupper(static_cast<unsigned char>(character)))
			hasLetter = true;
	}
	return hasLetter && word.find('_') != std::string::npos;
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsMakeDirective(const std::string& word) {
	static const std::unordered_set<std::string> directives = {
		"define", "else", "endef", "endif", "export", "ifdef", "ifeq",
		"ifndef", "ifneq", "include", "-include", "override", "private",
		"sinclude", "undefine", "unexport", "vpath"
	};
	return directives.find(word) != directives.end();
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::size_t
FirstNonWhitespace(const std::string& text, std::size_t start,
	std::size_t end) {
	while (start < end
		&& std::isspace(static_cast<unsigned char>(text[start]))) {
		++start;
	}
	return start;
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::size_t
LastNonWhitespace(const std::string& text, std::size_t start,
	std::size_t end) {
	while (end > start
		&& std::isspace(static_cast<unsigned char>(text[end - 1]))) {
		--end;
	}
	return end;
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightMakefileRange(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t lineStart = start;
	while (lineStart < end) {
		std::size_t lineEnd = text.find('\n', lineStart);
		if (lineEnd == std::string::npos || lineEnd > end)
			lineEnd = end;
		std::size_t contentStart = FirstNonWhitespace(text, lineStart, lineEnd);

		std::size_t wordEnd = contentStart;
		while (wordEnd < lineEnd
			&& !std::isspace(static_cast<unsigned char>(text[wordEnd]))) {
			++wordEnd;
		}
		std::string firstWord = text.substr(contentStart, wordEnd - contentStart);
		if (IsMakeDirective(firstWord))
			AddSpan(spans, contentStart, wordEnd, SyntaxKind::Keyword);

		if (contentStart < lineEnd && text[lineStart] != '\t') {
			std::size_t assignment = std::string::npos;
			const char* operators[] = {"::=", ":=", "?=", "+=", "!=", "="};
			for (const char* assignmentOperator : operators) {
				std::size_t found = text.find(assignmentOperator, contentStart);
				if (found < lineEnd
					&& (assignment == std::string::npos || found < assignment)) {
					assignment = found;
				}
			}
			std::size_t colon = text.find(':', contentStart);
			if (assignment != std::string::npos
				&& (colon == std::string::npos || colon >= assignment)) {
				std::size_t variableStart = contentStart;
				if (IsMakeDirective(firstWord))
					variableStart = FirstNonWhitespace(text, wordEnd, assignment);
				std::size_t variableEnd = LastNonWhitespace(text, variableStart,
					assignment);
				AddSpan(spans, variableStart, variableEnd, SyntaxKind::Variable);
				std::size_t operatorEnd = assignment + 1;
				while (operatorEnd < lineEnd
					&& (text[operatorEnd] == ':' || text[operatorEnd] == '?'
						|| text[operatorEnd] == '+' || text[operatorEnd] == '!'
						|| text[operatorEnd] == '=')) {
					++operatorEnd;
				}
				AddSpan(spans, assignment, operatorEnd, SyntaxKind::Keyword);
			} else if (colon < lineEnd) {
				std::size_t targetEnd = LastNonWhitespace(text, contentStart, colon);
				bool isSpecialTarget = text.compare(contentStart,
					targetEnd - contentStart, ".PHONY") == 0;
				SyntaxKind targetKind = isSpecialTarget
					? SyntaxKind::Preprocessor : SyntaxKind::Function;
				AddSpan(spans, contentStart, targetEnd, targetKind);
			}
		}

		std::size_t offset = contentStart;
		while (offset < lineEnd) {
			if (text[offset] == '#'
				&& (offset == contentStart || text[offset - 1] != '\\')) {
				AddSpan(spans, offset, lineEnd, SyntaxKind::Comment);
				break;
			}
			if (text[offset] == '$' && offset + 1 < lineEnd) {
				std::size_t variableEnd = offset + 2;
				if (text[offset + 1] == '(' || text[offset + 1] == '{') {
					char closing = text[offset + 1] == '(' ? ')' : '}';
					std::size_t closingOffset = text.find(closing, offset + 2);
					variableEnd = closingOffset < lineEnd
						? closingOffset + 1 : lineEnd;
				}
				AddSpan(spans, offset, variableEnd, SyntaxKind::Variable);
				offset = variableEnd;
				continue;
			}
			if (text[offset] == '\'' || text[offset] == '"') {
				char quote = text[offset];
				std::size_t stringEnd = offset + 1;
				while (stringEnd < lineEnd) {
					if (text[stringEnd] == '\\' && stringEnd + 1 < lineEnd) {
						stringEnd += 2;
						continue;
					}
					if (text[stringEnd++] == quote)
						break;
				}
				AddSpan(spans, offset, stringEnd, SyntaxKind::String);
				offset = stringEnd;
				continue;
			}
			if (std::isdigit(static_cast<unsigned char>(text[offset]))) {
				std::size_t numberEnd = offset + 1;
				while (numberEnd < lineEnd
					&& std::isdigit(static_cast<unsigned char>(text[numberEnd]))) {
					++numberEnd;
				}
				AddSpan(spans, offset, numberEnd, SyntaxKind::Number);
				offset = numberEnd;
				continue;
			}
			++offset;
		}
		lineStart = lineEnd < end ? lineEnd + 1 : end;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::size_t
CountRun(const std::string& text, std::size_t offset, std::size_t end,
	char marker) {
	std::size_t runEnd = offset;
	while (runEnd < end && text[runEnd] == marker)
		++runEnd;
	return runEnd - offset;
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsEscaped(const std::string& text, std::size_t offset, std::size_t start) {
	std::size_t slashes = 0;
	while (offset > start && text[offset - 1] == '\\') {
		--offset;
		++slashes;
	}
	return slashes % 2 != 0;
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::size_t
FindUnescaped(const std::string& text, const std::string& value,
	std::size_t start, std::size_t end) {
	std::size_t found = text.find(value, start);
	while (found < end) {
		if (found + value.size() <= end && !IsEscaped(text, found, start))
			return found;
		found = text.find(value, found + 1);
	}
	return std::string::npos;
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsMarkdownEntity(const std::string& text, std::size_t start,
	std::size_t end, std::size_t& entityEnd) {
	if (text[start] != '&')
		return false;
	std::size_t semicolon = text.find(';', start + 1);
	if (semicolon == std::string::npos || semicolon >= end
		|| semicolon - start > 32) {
		return false;
	}
	std::size_t offset = start + 1;
	bool numeric = false;
	bool hexadecimal = false;
	if (offset < semicolon && text[offset] == '#') {
		numeric = true;
		++offset;
		if (offset < semicolon && (text[offset] == 'x' || text[offset] == 'X')) {
			hexadecimal = true;
			++offset;
		}
	}
	if (offset == semicolon)
		return false;
	if (!numeric && !std::isalpha(static_cast<unsigned char>(text[offset])))
		return false;
	while (offset < semicolon) {
		bool valid = numeric
			? (hexadecimal
				? std::isxdigit(static_cast<unsigned char>(text[offset]))
				: std::isdigit(static_cast<unsigned char>(text[offset])))
			: std::isalnum(static_cast<unsigned char>(text[offset]));
		if (!valid)
			return false;
		++offset;
	}
	entityEnd = semicolon + 1;
	return true;
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsMarkdownWhitespace(char character) {
	return std::isspace(static_cast<unsigned char>(character));
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsMarkdownPunctuation(char character) {
	return std::ispunct(static_cast<unsigned char>(character));
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
MarkdownFlanking(const std::string& text, std::size_t offset,
	std::size_t length, std::size_t start, std::size_t end,
	bool& leftFlanking, bool& rightFlanking) {
	bool previousWhitespace = offset == start
		|| IsMarkdownWhitespace(text[offset - 1]);
	bool previousPunctuation = offset > start
		&& IsMarkdownPunctuation(text[offset - 1]);
	bool nextWhitespace = offset + length >= end
		|| IsMarkdownWhitespace(text[offset + length]);
	bool nextPunctuation = offset + length < end
		&& IsMarkdownPunctuation(text[offset + length]);
	leftFlanking = !nextWhitespace
		&& (!nextPunctuation || previousWhitespace || previousPunctuation);
	rightFlanking = !previousWhitespace
		&& (!previousPunctuation || nextWhitespace || nextPunctuation);
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::size_t
FindEmphasisClose(const std::string& text, std::size_t offset,
	std::size_t markerLength, std::size_t start, std::size_t end, char marker) {
	std::size_t candidate = text.find(marker, offset + markerLength);
	while (candidate < end) {
		if (IsEscaped(text, candidate, start)) {
			candidate = text.find(marker, candidate + 1);
			continue;
		}
		std::size_t runLength = CountRun(text, candidate, end, marker);
		if (runLength >= markerLength) {
			std::size_t closingOffset = candidate;
			if (markerLength > 1 && runLength > markerLength)
				closingOffset += runLength - markerLength;
			bool leftFlanking = false;
			bool rightFlanking = false;
			MarkdownFlanking(text, closingOffset, markerLength, start, end,
				leftFlanking, rightFlanking);
			bool canClose = rightFlanking;
			if (marker == '_')
				canClose = canClose && (!leftFlanking
					|| (closingOffset + markerLength < end
						&& IsMarkdownPunctuation(
							text[closingOffset + markerLength])));
			if (canClose)
				return closingOffset;
		}
		candidate = text.find(marker, candidate + runLength);
	}
	return std::string::npos;
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsMarkdownAutolink(const std::string& contents) {
	if (contents.empty() || contents.find_first_of(" \t\r\n\"")
		!= std::string::npos) {
		return false;
	}
	std::size_t colon = contents.find(':');
	if (colon > 0 && colon < 33
		&& std::isalpha(static_cast<unsigned char>(contents[0]))) {
		bool validScheme = true;
		for (std::size_t offset = 1; offset < colon; ++offset) {
			char character = contents[offset];
			if (!std::isalnum(static_cast<unsigned char>(character))
				&& character != '+' && character != '-' && character != '.') {
				validScheme = false;
				break;
			}
		}
		if (validScheme)
			return true;
	}
	std::size_t at = contents.find('@');
	return at > 0 && at + 1 < contents.size()
		&& contents.find('@', at + 1) == std::string::npos
		&& contents.find('.', at + 1) != std::string::npos;
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightMarkdownHtmlTag(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	AddSpan(spans, start, start + 1, SyntaxKind::MarkupDelimiter);
	std::size_t offset = start + 1;
	if (offset < end && (text[offset] == '/' || text[offset] == '!'
		|| text[offset] == '?')) {
		AddSpan(spans, offset, offset + 1, SyntaxKind::MarkupDelimiter);
		++offset;
	}
	while (offset < end && std::isspace(static_cast<unsigned char>(text[offset])))
		++offset;
	std::size_t nameEnd = offset;
	while (nameEnd < end && IsHtmlNameCharacter(text[nameEnd]))
		++nameEnd;
	AddSpan(spans, offset, nameEnd, SyntaxKind::Tag);
	offset = nameEnd;
	while (offset < end) {
		if (text[offset] == '>') {
			AddSpan(spans, offset, offset + 1, SyntaxKind::MarkupDelimiter);
			break;
		}
		if (text[offset] == '/' && offset + 1 < end
			&& text[offset + 1] == '>') {
			AddSpan(spans, offset, offset + 2, SyntaxKind::MarkupDelimiter);
			break;
		}
		if (text[offset] == '\'' || text[offset] == '"') {
			char quote = text[offset];
			std::size_t stringEnd = offset + 1;
			while (stringEnd < end && text[stringEnd] != quote)
				++stringEnd;
			if (stringEnd < end)
				++stringEnd;
			AddSpan(spans, offset, stringEnd, SyntaxKind::String);
			offset = stringEnd;
			continue;
		}
		if (IsHtmlNameCharacter(text[offset])) {
			std::size_t attributeEnd = offset + 1;
			while (attributeEnd < end
				&& IsHtmlNameCharacter(text[attributeEnd])) {
				++attributeEnd;
			}
			AddSpan(spans, offset, attributeEnd, SyntaxKind::Attribute);
			offset = attributeEnd;
			continue;
		}
		++offset;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


void HighlightMarkdownInline(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans);


bool
HighlightMarkdownLink(const std::string& text, std::size_t offset,
	std::size_t end, std::vector<SyntaxSpan>& spans, std::size_t& linkEnd) {
	bool image = text[offset] == '!';
	std::size_t opener = image ? offset + 1 : offset;
	if (opener >= end || text[opener] != '[')
		return false;
	std::size_t labelEnd = FindUnescaped(text, "]", opener + 1, end);
	if (labelEnd == std::string::npos)
		return false;

	std::size_t targetStart = labelEnd + 1;
	std::size_t targetEnd = std::string::npos;
	if (targetStart < end && text[targetStart] == '(') {
		targetEnd = FindUnescaped(text, ")", targetStart + 1, end);
	} else if (targetStart < end && text[targetStart] == '[') {
		targetEnd = FindUnescaped(text, "]", targetStart + 1, end);
	}
	if (targetEnd == std::string::npos)
		return false;

	AddSpan(spans, offset, opener + 1, SyntaxKind::MarkupDelimiter);
	AddSpan(spans, opener + 1, labelEnd, SyntaxKind::Attribute);
	AddSpan(spans, labelEnd, targetStart + 1, SyntaxKind::MarkupDelimiter);
	if (text[targetStart] == '(') {
		std::size_t destinationStart = FirstNonWhitespace(text,
			targetStart + 1, targetEnd);
		std::size_t destinationEnd = destinationStart;
		if (destinationStart < targetEnd && text[destinationStart] == '<') {
			destinationEnd = text.find('>', destinationStart + 1);
			destinationEnd = destinationEnd < targetEnd
				? destinationEnd + 1 : targetEnd;
		} else {
			while (destinationEnd < targetEnd && !std::isspace(
				static_cast<unsigned char>(text[destinationEnd]))) {
				++destinationEnd;
			}
		}
		AddSpan(spans, destinationStart, destinationEnd, SyntaxKind::Entity);
		std::size_t titleStart = FirstNonWhitespace(text, destinationEnd,
			targetEnd);
		if (titleStart < targetEnd)
			AddSpan(spans, titleStart, targetEnd, SyntaxKind::String);
	} else
		AddSpan(spans, targetStart + 1, targetEnd, SyntaxKind::Entity);
	AddSpan(spans, targetEnd, targetEnd + 1, SyntaxKind::MarkupDelimiter);
	HighlightMarkdownInline(text, opener + 1, labelEnd, spans);
	linkEnd = targetEnd + 1;
	return true;
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightMarkdownInline(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t offset = start;
	while (offset < end) {
		if (text[offset] == '\\' && offset + 1 < end
			&& std::ispunct(static_cast<unsigned char>(text[offset + 1]))) {
			AddSpan(spans, offset, offset + 2, SyntaxKind::Entity);
			offset += 2;
			continue;
		}
		std::size_t entityEnd = 0;
		if (IsMarkdownEntity(text, offset, end, entityEnd)) {
			AddSpan(spans, offset, entityEnd, SyntaxKind::Entity);
			offset = entityEnd;
			continue;
		}
		if (text[offset] == '`') {
			std::size_t markerLength = CountRun(text, offset, end, '`');
			std::string closing(markerLength, '`');
			std::size_t codeEnd = FindUnescaped(text, closing,
				offset + markerLength, end);
			codeEnd = codeEnd == std::string::npos
				? end : codeEnd + markerLength;
			AddSpan(spans, offset, codeEnd, SyntaxKind::String);
			offset = codeEnd;
			continue;
		}
		if (text[offset] == '[' || (text[offset] == '!' && offset + 1 < end
			&& text[offset + 1] == '[')) {
			std::size_t linkEnd = 0;
			if (HighlightMarkdownLink(text, offset, end, spans, linkEnd)) {
				offset = linkEnd;
				continue;
			}
		}
		if (text[offset] == '<') {
			std::size_t close = text.find('>', offset + 1);
			if (close < end) {
				std::string contents = text.substr(offset + 1, close - offset - 1);
				bool autolink = IsMarkdownAutolink(contents);
				if (autolink) {
					AddSpan(spans, offset, close + 1, SyntaxKind::Entity);
				} else
					HighlightMarkdownHtmlTag(text, offset, close + 1, spans);
				offset = close + 1;
				continue;
			}
		}
		if ((text[offset] == '*' || text[offset] == '_')
			&& !IsEscaped(text, offset, start)) {
			char marker = text[offset];
			std::size_t available = CountRun(text, offset, end, marker);
			std::size_t markerLength = std::min<std::size_t>(available, 3);
			bool leftFlanking = false;
			bool rightFlanking = false;
			MarkdownFlanking(text, offset, markerLength, start, end,
				leftFlanking, rightFlanking);
			bool canOpen = leftFlanking;
			if (marker == '_')
				canOpen = canOpen && (!rightFlanking || (offset > start
					&& IsMarkdownPunctuation(text[offset - 1])));
			if (canOpen) {
				std::size_t emphasisEnd = FindEmphasisClose(text, offset,
					markerLength, start, end, marker);
				if (emphasisEnd < end && emphasisEnd > offset + markerLength) {
					AddSpan(spans, offset, offset + markerLength,
						SyntaxKind::MarkupDelimiter);
					AddSpan(spans, offset + markerLength, emphasisEnd,
						markerLength >= 2 ? SyntaxKind::Keyword
							: SyntaxKind::Type);
					AddSpan(spans, emphasisEnd, emphasisEnd + markerLength,
						SyntaxKind::MarkupDelimiter);
					HighlightMarkdownInline(text, offset + markerLength,
						emphasisEnd, spans);
					offset = emphasisEnd + markerLength;
					continue;
				}
			}
		}
		++offset;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


bool
IsMarkdownRule(const std::string& text, std::size_t start, std::size_t end,
	char& marker) {
	marker = '\0';
	std::size_t count = 0;
	for (std::size_t offset = start; offset < end; ++offset) {
		if (std::isspace(static_cast<unsigned char>(text[offset])))
			continue;
		if (text[offset] != '*' && text[offset] != '-' && text[offset] != '_')
			return false;
		if (marker == '\0')
			marker = text[offset];
		else if (text[offset] != marker)
			return false;
		++count;
	}
	return count >= 3;
}
//---------------------------------------------------------------------------------------------------------------------------------//


std::size_t
HighlightMarkdownPrefixes(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t offset = start;
	while (offset < end) {
		while (offset < end && (text[offset] == ' ' || text[offset] == '\t'))
			++offset;
		if (offset < end && text[offset] == '>') {
			AddSpan(spans, offset, offset + 1, SyntaxKind::MarkupDelimiter);
			++offset;
			continue;
		}
		std::size_t markerEnd = offset;
		if (markerEnd < end && (text[markerEnd] == '-'
			|| text[markerEnd] == '*' || text[markerEnd] == '+')) {
			++markerEnd;
		} else {
			while (markerEnd < end && std::isdigit(
				static_cast<unsigned char>(text[markerEnd]))) {
				++markerEnd;
			}
			if (markerEnd == offset || markerEnd >= end
				|| (text[markerEnd] != '.' && text[markerEnd] != ')')) {
				break;
			}
			++markerEnd;
		}
		if (markerEnd >= end || !std::isspace(
			static_cast<unsigned char>(text[markerEnd]))) {
			break;
		}
		AddSpan(spans, offset, markerEnd, SyntaxKind::Keyword);
		offset = markerEnd;
	}
	return FirstNonWhitespace(text, offset, end);
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightMarkdownReferenceDefinition(const std::string& text,
	std::size_t start, std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t labelEnd = FindUnescaped(text, "]", start + 1, end);
	if (labelEnd == std::string::npos || labelEnd + 1 >= end
		|| text[labelEnd + 1] != ':') {
		return;
	}
	AddSpan(spans, start, start + 1, SyntaxKind::MarkupDelimiter);
	AddSpan(spans, start + 1, labelEnd, SyntaxKind::Attribute);
	AddSpan(spans, labelEnd, labelEnd + 2, SyntaxKind::MarkupDelimiter);
	std::size_t destinationStart = FirstNonWhitespace(text, labelEnd + 2, end);
	std::size_t destinationEnd = destinationStart;
	if (destinationStart < end && text[destinationStart] == '<') {
		destinationEnd = text.find('>', destinationStart + 1);
		destinationEnd = destinationEnd < end ? destinationEnd + 1 : end;
	} else {
		while (destinationEnd < end && !std::isspace(
			static_cast<unsigned char>(text[destinationEnd]))) {
			++destinationEnd;
		}
	}
	AddSpan(spans, destinationStart, destinationEnd, SyntaxKind::Entity);
	std::size_t titleStart = FirstNonWhitespace(text, destinationEnd, end);
	if (titleStart < end)
		AddSpan(spans, titleStart, end, SyntaxKind::String);
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightMarkdownRange(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t lineStart = start;
	std::size_t previousStart = start;
	std::size_t previousEnd = start;
	char fenceMarker = '\0';
	std::size_t fenceLength = 0;
	bool inHtmlComment = false;
	while (lineStart < end) {
		std::size_t lineEnd = text.find('\n', lineStart);
		if (lineEnd == std::string::npos || lineEnd > end)
			lineEnd = end;
		std::size_t contentStart = FirstNonWhitespace(text, lineStart, lineEnd);

		if (inHtmlComment) {
			std::size_t commentEnd = text.find("-->", lineStart);
			if (commentEnd < lineEnd) {
				AddSpan(spans, lineStart, commentEnd + 3, SyntaxKind::Comment);
				inHtmlComment = false;
				HighlightMarkdownInline(text, commentEnd + 3, lineEnd, spans);
			} else
				AddSpan(spans, lineStart, lineEnd, SyntaxKind::Comment);
		} else if (fenceMarker != '\0') {
			std::size_t closeStart = FirstNonWhitespace(text, lineStart, lineEnd);
			std::size_t closeLength = CountRun(text, closeStart, lineEnd,
				fenceMarker);
			std::size_t closeEnd = FirstNonWhitespace(text,
				closeStart + closeLength, lineEnd);
			if (closeLength >= fenceLength && closeEnd == lineEnd) {
				AddSpan(spans, closeStart, lineEnd, SyntaxKind::Preprocessor);
				fenceMarker = '\0';
				fenceLength = 0;
			} else
				AddSpan(spans, lineStart, lineEnd, SyntaxKind::String);
		} else {
			std::size_t indent = contentStart - lineStart;
			bool setextLine = contentStart < lineEnd
				&& (text[contentStart] == '=' || text[contentStart] == '-')
				&& text.find_first_not_of("=- \t", contentStart) >= lineEnd
				&& previousEnd > previousStart;
			char ruleMarker = '\0';
			bool ruleLine = !setextLine
				&& IsMarkdownRule(text, contentStart, lineEnd, ruleMarker);
			std::size_t inlineStart = setextLine || ruleLine
				? contentStart : HighlightMarkdownPrefixes(text, lineStart,
					lineEnd, spans);
			std::size_t runLength = inlineStart < lineEnd
				? CountRun(text, inlineStart, lineEnd, text[inlineStart]) : 0;
			bool opensFence = inlineStart < lineEnd
				&& (text[inlineStart] == '`' || text[inlineStart] == '~')
				&& runLength >= 3;
			if (opensFence) {
				fenceMarker = text[inlineStart];
				fenceLength = runLength;
				AddSpan(spans, inlineStart, lineEnd, SyntaxKind::Preprocessor);
			} else if (indent >= 4 && inlineStart == contentStart) {
				AddSpan(spans, contentStart, lineEnd, SyntaxKind::String);
			} else if (text.compare(inlineStart, 4, "<!--") == 0) {
				std::size_t commentEnd = text.find("-->", inlineStart + 4);
				if (commentEnd < lineEnd) {
					AddSpan(spans, inlineStart, commentEnd + 3,
						SyntaxKind::Comment);
					HighlightMarkdownInline(text, commentEnd + 3, lineEnd, spans);
				} else {
					AddSpan(spans, inlineStart, lineEnd, SyntaxKind::Comment);
					inHtmlComment = true;
				}
			} else {
				if (setextLine) {
					AddSpan(spans, inlineStart, lineEnd,
						SyntaxKind::Preprocessor);
					AddSpan(spans, previousStart, previousEnd, SyntaxKind::Tag);
				} else if (ruleLine) {
					AddSpan(spans, inlineStart, lineEnd, SyntaxKind::Preprocessor);
				} else if (inlineStart < lineEnd && text[inlineStart] == '#') {
					std::size_t markerEnd = inlineStart;
					while (markerEnd < lineEnd && text[markerEnd] == '#')
						++markerEnd;
					if (markerEnd - inlineStart <= 6 && markerEnd < lineEnd
						&& std::isspace(static_cast<unsigned char>(
							text[markerEnd]))) {
						AddSpan(spans, inlineStart, markerEnd,
							SyntaxKind::Preprocessor);
						inlineStart = FirstNonWhitespace(text, markerEnd, lineEnd);
						AddSpan(spans, inlineStart, lineEnd, SyntaxKind::Tag);
					}
					HighlightMarkdownInline(text, inlineStart, lineEnd, spans);
				} else if (inlineStart < lineEnd && text[inlineStart] == '['
					&& text.find("]:", inlineStart + 1) < lineEnd) {
					HighlightMarkdownReferenceDefinition(text, inlineStart, lineEnd,
						spans);
				} else
					HighlightMarkdownInline(text, inlineStart, lineEnd, spans);
			}
		}
		previousStart = contentStart;
		previousEnd = LastNonWhitespace(text, contentStart, lineEnd);
		lineStart = lineEnd < end ? lineEnd + 1 : end;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightCppRange(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t offset = start;
	while (offset < end) {
		if (offset + 1 < end && text[offset] == '/' && text[offset + 1] == '/') {
			std::size_t commentEnd = text.find('\n', offset + 2);
			if (commentEnd == std::string::npos || commentEnd > end)
				commentEnd = end;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (offset + 1 < end && text[offset] == '/' && text[offset + 1] == '*') {
			std::size_t commentEnd = text.find("*/", offset + 2);
			if (commentEnd == std::string::npos || commentEnd + 2 > end)
				commentEnd = end;
			else
				commentEnd += 2;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (text[offset] == '#') {
			std::size_t directiveEnd = offset + 1;
			while (directiveEnd < end
				&& std::isspace(static_cast<unsigned char>(text[directiveEnd]))) {
				++directiveEnd;
			}
			while (directiveEnd < end
				&& IsIdentifierCharacter(text[directiveEnd])) {
				++directiveEnd;
			}
			AddSpan(spans, offset, directiveEnd, SyntaxKind::Preprocessor);
			offset = directiveEnd;
			continue;
		}
		if (text[offset] == '<') {
			std::size_t lineStart = text.rfind('\n', offset);
			std::size_t includeStart = lineStart == std::string::npos
				? 0 : lineStart + 1;
			if (text.find("#include", includeStart) < offset) {
				std::size_t includeEnd = text.find('>', offset + 1);
				if (includeEnd == std::string::npos || includeEnd >= end)
					includeEnd = end;
				else
					++includeEnd;
				AddSpan(spans, offset, includeEnd, SyntaxKind::String);
				offset = includeEnd;
				continue;
			}
		}
		if (text[offset] == '\'' || text[offset] == '"') {
			char quote = text[offset];
			std::size_t stringEnd = offset + 1;
			while (stringEnd < end) {
				if (text[stringEnd] == '\\' && stringEnd + 1 < end) {
					stringEnd += 2;
					continue;
				}
				if (text[stringEnd++] == quote)
					break;
			}
			AddSpan(spans, offset, stringEnd, SyntaxKind::String);
			offset = stringEnd;
			continue;
		}
		if (IsIdentifierStart(text[offset])) {
			std::size_t wordEnd = offset + 1;
			while (wordEnd < end && IsIdentifierCharacter(text[wordEnd]))
				++wordEnd;
			std::string word = text.substr(offset, wordEnd - offset);
			std::size_t next = wordEnd;
			while (next < end
				&& std::isspace(static_cast<unsigned char>(text[next]))) {
				++next;
			}
			if (IsCppType(word))
				AddSpan(spans, offset, wordEnd, SyntaxKind::Type);
			else if (IsCppKeyword(word))
				AddSpan(spans, offset, wordEnd, SyntaxKind::Keyword);
			else if (IsCppConstant(word))
				AddSpan(spans, offset, wordEnd, SyntaxKind::Entity);
			else if (next < end && text[next] == '(')
				AddSpan(spans, offset, wordEnd, SyntaxKind::Function);
			else if ((word.size() > 1 && word[0] == 'B'
				&& std::isupper(static_cast<unsigned char>(word[1])))
				|| std::isupper(static_cast<unsigned char>(word[0])))
				AddSpan(spans, offset, wordEnd, SyntaxKind::Type);
			offset = wordEnd;
			continue;
		}
		if (std::isdigit(static_cast<unsigned char>(text[offset]))) {
			std::size_t numberEnd = offset + 1;
			while (numberEnd < end
				&& (std::isalnum(static_cast<unsigned char>(text[numberEnd]))
					|| text[numberEnd] == '.' || text[numberEnd] == '_')) {
				++numberEnd;
			}
			AddSpan(spans, offset, numberEnd, SyntaxKind::Number);
			offset = numberEnd;
			continue;
		}
		++offset;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightRdefRange(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t offset = start;
	bool expectResourceName = false;
	while (offset < end) {
		if (offset + 1 < end && text[offset] == '/' && text[offset + 1] == '/') {
			std::size_t commentEnd = text.find('\n', offset + 2);
			if (commentEnd == std::string::npos || commentEnd > end)
				commentEnd = end;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (offset + 1 < end && text[offset] == '/' && text[offset + 1] == '*') {
			std::size_t commentEnd = text.find("*/", offset + 2);
			if (commentEnd == std::string::npos || commentEnd + 2 > end)
				commentEnd = end;
			else
				commentEnd += 2;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (text[offset] == '\'' || text[offset] == '"') {
			char quote = text[offset];
			std::size_t stringEnd = offset + 1;
			while (stringEnd < end) {
				if (text[stringEnd] == '\\' && stringEnd + 1 < end) {
					stringEnd += 2;
					continue;
				}
				if (text[stringEnd++] == quote)
					break;
			}
			AddSpan(spans, offset, stringEnd, SyntaxKind::String);
			offset = stringEnd;
			continue;
		}
		if (text[offset] == '#') {
			std::size_t directiveEnd = offset + 1;
			while (directiveEnd < end
				&& IsIdentifierCharacter(text[directiveEnd])) {
				++directiveEnd;
			}
			if (directiveEnd > offset + 1) {
				AddSpan(spans, offset, directiveEnd, SyntaxKind::Keyword);
				offset = directiveEnd;
				continue;
			}
		}
		if (expectResourceName && text[offset] == '(')
			expectResourceName = false;
		if (IsIdentifierStart(text[offset])) {
			std::size_t wordEnd = offset + 1;
			while (wordEnd < end && IsIdentifierCharacter(text[wordEnd]))
				++wordEnd;
			std::string word = text.substr(offset, wordEnd - offset);
			std::size_t next = wordEnd;
			while (next < end
				&& std::isspace(static_cast<unsigned char>(text[next]))) {
				++next;
			}
			if (IsRdefKeyword(word)) {
				AddSpan(spans, offset, wordEnd, SyntaxKind::Keyword);
				expectResourceName = word == "resource";
			} else if (expectResourceName || (next < end && text[next] == '=')) {
				AddSpan(spans, offset, wordEnd, SyntaxKind::Attribute);
				expectResourceName = false;
			}
			offset = wordEnd;
			continue;
		}
		if (std::isdigit(static_cast<unsigned char>(text[offset]))) {
			std::size_t numberEnd = offset + 1;
			while (numberEnd < end
				&& (std::isalnum(static_cast<unsigned char>(text[numberEnd]))
					|| text[numberEnd] == '.' || text[numberEnd] == '_')) {
				++numberEnd;
			}
			AddSpan(spans, offset, numberEnd, SyntaxKind::Number);
			offset = numberEnd;
			continue;
		}
		++offset;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightPhpRange(const std::string& text, std::size_t start,
	std::size_t end, std::vector<SyntaxSpan>& spans) {
	std::size_t offset = start;
	while (offset < end) {
		if (offset + 1 < end && text[offset] == '/' && text[offset + 1] == '/') {
			std::size_t commentEnd = text.find('\n', offset + 2);
			if (commentEnd == std::string::npos || commentEnd > end)
				commentEnd = end;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (text[offset] == '#') {
			std::size_t commentEnd = text.find('\n', offset + 1);
			if (commentEnd == std::string::npos || commentEnd > end)
				commentEnd = end;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (offset + 1 < end && text[offset] == '/' && text[offset + 1] == '*') {
			std::size_t commentEnd = text.find("*/", offset + 2);
			if (commentEnd == std::string::npos || commentEnd + 2 > end)
				commentEnd = end;
			else
				commentEnd += 2;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (text[offset] == '\'' || text[offset] == '"') {
			char quote = text[offset];
			std::size_t stringEnd = offset + 1;
			while (stringEnd < end) {
				if (text[stringEnd] == '\\' && stringEnd + 1 < end) {
					stringEnd += 2;
					continue;
				}
				if (text[stringEnd++] == quote)
					break;
			}
			AddSpan(spans, offset, stringEnd, SyntaxKind::String);
			offset = stringEnd;
			continue;
		}
		if (text[offset] == '$' && offset + 1 < end
			&& IsIdentifierStart(text[offset + 1])) {
			std::size_t variableEnd = offset + 2;
			while (variableEnd < end && IsIdentifierCharacter(text[variableEnd]))
				++variableEnd;
			AddSpan(spans, offset, variableEnd, SyntaxKind::Variable);
			offset = variableEnd;
			continue;
		}
		if (IsIdentifierStart(text[offset])) {
			std::size_t wordEnd = offset + 1;
			while (wordEnd < end && IsIdentifierCharacter(text[wordEnd]))
				++wordEnd;
			std::string word = text.substr(offset, wordEnd - offset);
			for (char& character : word) {
				character = static_cast<char>(std::tolower(
					static_cast<unsigned char>(character)));
			}
			if (IsPhpKeyword(word))
				AddSpan(spans, offset, wordEnd, SyntaxKind::Keyword);
			offset = wordEnd;
			continue;
		}
		if (std::isdigit(static_cast<unsigned char>(text[offset]))) {
			std::size_t numberEnd = offset + 1;
			while (numberEnd < end
				&& (std::isalnum(static_cast<unsigned char>(text[numberEnd]))
					|| text[numberEnd] == '.' || text[numberEnd] == '_')) {
				++numberEnd;
			}
			AddSpan(spans, offset, numberEnd, SyntaxKind::Number);
			offset = numberEnd;
			continue;
		}
		++offset;
	}
}
//---------------------------------------------------------------------------------------------------------------------------------//


void
HighlightHtmlTag(const std::string& text, std::size_t& offset,
	std::vector<SyntaxSpan>& spans) {
	std::size_t end = text.find('>', offset + 1);
	if (end == std::string::npos)
		end = text.size();
	else
		++end;

	std::size_t cursor = offset;
	AddSpan(spans, cursor, cursor + 1, SyntaxKind::MarkupDelimiter);
	++cursor;
	if (cursor < end && (text[cursor] == '/' || text[cursor] == '!')) {
		AddSpan(spans, cursor, cursor + 1, SyntaxKind::MarkupDelimiter);
		++cursor;
	}
	while (cursor < end && std::isspace(static_cast<unsigned char>(text[cursor])))
		++cursor;
	std::size_t tagNameEnd = cursor;
	while (tagNameEnd < end && IsHtmlNameCharacter(text[tagNameEnd]))
		++tagNameEnd;
	AddSpan(spans, cursor, tagNameEnd, SyntaxKind::Tag);
	cursor = tagNameEnd;

	while (cursor < end) {
		if (text[cursor] == '>') {
			AddSpan(spans, cursor, cursor + 1, SyntaxKind::MarkupDelimiter);
			++cursor;
			break;
		}
		if (text[cursor] == '/' && cursor + 1 < end
			&& text[cursor + 1] == '>') {
			AddSpan(spans, cursor, cursor + 2, SyntaxKind::MarkupDelimiter);
			cursor += 2;
			break;
		}
		if (std::isspace(static_cast<unsigned char>(text[cursor]))) {
			++cursor;
			continue;
		}
		if (text[cursor] == '\'' || text[cursor] == '"') {
			char quote = text[cursor];
			std::size_t stringEnd = cursor + 1;
			while (stringEnd < end && text[stringEnd] != quote)
				++stringEnd;
			if (stringEnd < end)
				++stringEnd;
			AddSpan(spans, cursor, stringEnd, SyntaxKind::String);
			cursor = stringEnd;
			continue;
		}
		if (IsHtmlNameCharacter(text[cursor])) {
			std::size_t attributeEnd = cursor + 1;
			while (attributeEnd < end && IsHtmlNameCharacter(text[attributeEnd]))
				++attributeEnd;
			AddSpan(spans, cursor, attributeEnd, SyntaxKind::Attribute);
			cursor = attributeEnd;
			continue;
		}
		++cursor;
	}
	offset = end;
}
//---------------------------------------------------------------------------------------------------------------------------------//


} // namespace


std::vector<SyntaxSpan>
BuildSyntaxSpans(const std::string& text, SyntaxLanguage language) {
	std::vector<SyntaxSpan> spans;
	if (language == SyntaxLanguage::PlainText)
		return spans;
	if (language == SyntaxLanguage::Rdef) {
		HighlightRdefRange(text, 0, text.size(), spans);
		return spans;
	}
	if (language == SyntaxLanguage::Cpp) {
		HighlightCppRange(text, 0, text.size(), spans);
		return spans;
	}
	if (language == SyntaxLanguage::Makefile) {
		HighlightMakefileRange(text, 0, text.size(), spans);
		return spans;
	}
	if (language == SyntaxLanguage::Markdown) {
		HighlightMarkdownRange(text, 0, text.size(), spans);
		return spans;
	}

	std::size_t offset = 0;
	while (offset < text.size()) {
		if (StartsWith(text, offset, "<!--")) {
			std::size_t commentEnd = text.find("-->", offset + 4);
			if (commentEnd == std::string::npos)
				commentEnd = text.size();
			else
				commentEnd += 3;
			AddSpan(spans, offset, commentEnd, SyntaxKind::Comment);
			offset = commentEnd;
			continue;
		}
		if (StartsWith(text, offset, "<?")) {
			std::size_t openerEnd = offset + 2;
			while (openerEnd < text.size()
				&& IsIdentifierCharacter(text[openerEnd])) {
				++openerEnd;
			}
			AddSpan(spans, offset, openerEnd, SyntaxKind::Keyword);
			std::size_t close = text.find("?>", openerEnd);
			std::size_t phpEnd = close == std::string::npos ? text.size() : close;
			HighlightPhpRange(text, openerEnd, phpEnd, spans);
			if (close == std::string::npos) {
				offset = text.size();
			} else {
				AddSpan(spans, close, close + 2, SyntaxKind::Keyword);
				offset = close + 2;
			}
			continue;
		}
		if (text[offset] == '<') {
			HighlightHtmlTag(text, offset, spans);
			continue;
		}
		if (text[offset] == '&') {
			std::size_t entityEnd = text.find(';', offset + 1);
			if (entityEnd != std::string::npos && entityEnd - offset <= 32) {
				AddSpan(spans, offset, entityEnd + 1, SyntaxKind::Entity);
				offset = entityEnd + 1;
				continue;
			}
		}
		++offset;
	}
	return spans;
}
//---------------------------------------------------------------------------------------------------------------------------------//


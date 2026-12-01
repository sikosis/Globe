#ifndef GLOBE_EDITOR_WINDOW_H
#define GLOBE_EDITOR_WINDOW_H

#include <Entry.h>
#include <Messenger.h>
#include <String.h>
#include <Window.h>

#include "RemoteTransfer.h"

class BFilePanel;
class BMenuBar;
class BMessageRunner;
class BScrollView;
class BStringView;
class BTextView;
class BView;

class EditorWindow : public BWindow {
public:
	EditorWindow(const char* documentID, const entry_ref* document = nullptr,
		bool readOnly = false, bool presentation = false,
		int64 automationSession = 0, float presentationFontSize = 16.0f);
	~EditorWindow() override;

	const char* DocumentID() const;
	status_t GetSupportedSuites(BMessage* message) override;
	bool IsPristine() const;
	status_t InitialDocumentStatus() const;
	status_t OpenDocument(const entry_ref& document);
	status_t OpenRemoteDocument(const RemoteLocation& remote);
	void SetAutomationSession(int64 session);
	int64 AutomationSession() const;
	void MessageReceived(BMessage* message) override;
	bool QuitRequested() override;
	BHandler* ResolveSpecifier(BMessage* message, int32 index,
		BMessage* specifier, int32 form, const char* property) override;

private:
	enum class PendingAction {
		None,
		Close,
		PreviewBrowser,
		PreviewTororu
	};

	status_t _SaveDocument();
	status_t _SaveDocumentAs(const entry_ref& directory, const char* name);
	status_t _CreateRemoteWorkingDocument(const char* name);
	status_t _UploadRemoteDocument();
	bool _HandleScriptingMessage(BMessage* message);
	void _ReplyWithScrollState(BMessage* message);
	float _VerticalScrollMaximum() const;
	void _ShowOpenPanel();
	void _ShowSavePanel();
	void _ShowRemotePanel(bool save);
	void _ApplySyntaxHighlighting();
	void _ScheduleSyntaxHighlighting();
	void _InsertTagTemplate(const char* tagTemplate);
	void _InsertSnippet(const char* snippet);
	void _ScheduleTagCompletion();
	void _ShowTagCompletion();
	void _Preview(PendingAction action);
	status_t _LaunchPreview(PendingAction action);
	void _ResetScrollPosition();
	void _SetDocument(const entry_ref& document);
	void _SetModified(bool modified);
	const char* _FileTypeLabel() const;
	void _UpdateStatus();
	void _UpdateTitle();

	BMenuBar* fMenuBar;
	BView* fTagToolbar;
	BView* fLineNumberView;
	BTextView* fTextView;
	BScrollView* fScrollView;
	BStringView* fStatusView;
	BMessageRunner* fHighlightRunner;
	BMessageRunner* fTagCompletionRunner;
	BWindow* fTagLauncher;
	BFilePanel* fOpenPanel;
	BFilePanel* fSavePanel;
	entry_ref fDocument;
	BString fDocumentID;
	status_t fInitialDocumentStatus;
	bool fHasDocument;
	bool fHasRemoteDocument;
	RemoteLocation fRemoteDocument;
	bool fModified;
	bool fReadOnly;
	bool fPresentation;
	int64 fAutomationSession;
	bool fPresentationMode;
	PendingAction fPendingAction;
};

#endif

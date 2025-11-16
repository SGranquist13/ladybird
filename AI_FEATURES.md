# AI Features

This fork of Ladybird includes AI-powered features to enhance your browsing experience.

## Features

### 1. AI Context Menu Actions

Right-click on any page to access AI-powered features:

#### **AI: Summarize Page**
- Available from any page's right-click menu
- Summarizes the entire page content using AI
- Perfect for quickly understanding long articles or documentation

#### **AI: Explain This** (when text is selected)
- Appears in right-click menu when you have text selected
- Provides a clear explanation of the selected text
- Helpful for understanding complex technical terms or concepts

#### **AI: Translate** (when text is selected)
- Appears in right-click menu when you have text selected
- Translates selected text to English (or other configured languages)
- Fast and convenient in-context translation

## Configuration

To use these AI features, you'll need to configure an AI API:

1. Open browser settings
2. Navigate to AI Features section
3. Configure your AI provider:
   - **OpenAI**: Requires API key from https://platform.openai.com
   - **Anthropic**: Requires API key from https://console.anthropic.com
   - **Local LLM**: Configure your local endpoint
   - **Custom**: Use any OpenAI-compatible API

### Supported AI Providers

- **OpenAI** (GPT-3.5, GPT-4)
- **Anthropic** (Claude)
- **Local LLMs** (Llama, Mistral, etc. via Ollama or similar)
- **Custom endpoints** (any OpenAI-compatible API)

## Architecture

### Files Modified/Added:

```
Libraries/LibWebView/
├── AIService.h          # AI service interface
├── AIService.cpp        # AI service implementation
├── Menu.h               # Added AI ActionIDs
├── ViewImplementation.h # Added AI action member variables
├── ViewImplementation.cpp # AI context menu implementation
└── CMakeLists.txt       # Added AIService to build
```

### How It Works

1. **Action Registration**: AI actions are registered in `ViewImplementation::initialize_context_menus()`
2. **Context Menu Integration**: Actions appear in the page context menu
3. **Dynamic Visibility**: "Explain" and "Translate" actions only show when text is selected
4. **AI Service**: `AIService` handles communication with AI providers
5. **Async Promises**: Uses LibCore's Promise API for non-blocking AI calls

## Implementation Details

### ActionIDs (Menu.h)
```cpp
enum class ActionID {
    // ...
    SummarizePage,
    ExplainSelectedText,
    TranslateSelection,
    // ...
};
```

### AI Service API
```cpp
class AIService {
    NonnullRefPtr<Core::Promise<String>> summarize_text(String const& text);
    NonnullRefPtr<Core::Promise<String>> explain_text(String const& text);
    NonnullRefPtr<Core::Promise<String>> translate_text(String const& text, String const& target_language);
};
```

## Future Enhancements

Potential additions for the future:

- **AI Sidebar**: Persistent chat interface for page-specific questions
- **Smart Search**: Natural language search within pages
- **Auto-summarization**: Automatic summary generation for long pages
- **Reading Mode**: AI-enhanced reader view with content cleanup
- **Grammar Check**: AI-powered grammar checking in text fields
- **Code Explanation**: Special handling for code snippets
- **Image Analysis**: Describe images using vision models

## Privacy & Security

- All AI processing can be done via local LLMs (no data sent to third parties)
- API keys are stored securely in browser settings
- Users have full control over which AI provider is used
- No data is collected or sent without explicit user action

## License

These AI features are licensed under the same 2-clause BSD license as Ladybird.

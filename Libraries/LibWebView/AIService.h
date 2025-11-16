/*
 * Copyright (c) 2025, Ladybird contributors.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <AK/Function.h>
#include <AK/String.h>
#include <LibCore/Promise.h>

namespace WebView {

enum class AIProvider {
    OpenAI,
    Anthropic,
    LocalLLM,
    Custom
};

struct AIServiceConfig {
    AIProvider provider { AIProvider::OpenAI };
    String api_key;
    String api_endpoint; // For custom endpoints
    String model { "gpt-3.5-turbo"_string };
};

class AIService {
public:
    static AIService& the();

    void set_config(AIServiceConfig config);
    AIServiceConfig const& config() const { return m_config; }

    // Summarize page content
    NonnullRefPtr<Core::Promise<String>> summarize_text(String const& text);

    // Explain selected text
    NonnullRefPtr<Core::Promise<String>> explain_text(String const& text);

    // Translate text
    NonnullRefPtr<Core::Promise<String>> translate_text(String const& text, String const& target_language = "English"_string);

private:
    AIService() = default;

    // Generic API call method
    NonnullRefPtr<Core::Promise<String>> call_ai_api(String const& prompt);

    AIServiceConfig m_config;
};

}

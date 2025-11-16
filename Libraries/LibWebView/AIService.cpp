/*
 * Copyright (c) 2025, Ladybird contributors.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <AK/JsonObject.h>
#include <AK/JsonValue.h>
#include <LibCore/Promise.h>
#include <LibWebView/AIService.h>
#include <LibWebView/Application.h>

namespace WebView {

AIService& AIService::the()
{
    static AIService s_instance;
    return s_instance;
}

void AIService::set_config(AIServiceConfig config)
{
    m_config = move(config);
}

NonnullRefPtr<Core::Promise<String>> AIService::summarize_text(String const& text)
{
    auto prompt = MUST(String::formatted(
        "Please provide a concise summary of the following text:\n\n{}", text));
    return call_ai_api(prompt);
}

NonnullRefPtr<Core::Promise<String>> AIService::explain_text(String const& text)
{
    auto prompt = MUST(String::formatted(
        "Please explain the following text in simple terms:\n\n{}", text));
    return call_ai_api(prompt);
}

NonnullRefPtr<Core::Promise<String>> AIService::translate_text(String const& text, String const& target_language)
{
    auto prompt = MUST(String::formatted(
        "Please translate the following text to {}:\n\n{}", target_language, text));
    return call_ai_api(prompt);
}

NonnullRefPtr<Core::Promise<String>> AIService::call_ai_api(String const& prompt)
{
    auto promise = Core::Promise<String>::construct();

    // Check if API key is configured
    if (m_config.api_key.is_empty()) {
        promise->reject(Error::from_string_literal("AI API key not configured. Please set up AI features in settings."));
        return promise;
    }

    // For now, we'll implement a simple HTTP request to OpenAI API
    // In a production version, this would use LibCore's networking capabilities
    // and support multiple AI providers

    // TODO: Implement actual HTTP request using LibCore
    // This is a placeholder that simulates an AI response

    // For demonstration purposes, return a mock response
    // In production, this should make an actual HTTP request
    auto mock_response = MUST(String::formatted(
        "[AI Response]\n"
        "Note: AI features require API configuration.\n"
        "Configure your AI API key in browser settings.\n\n"
        "Prompt was: {}", prompt.substring_view(0, min(100, prompt.bytes_as_string_view().length()))));

    promise->resolve(move(mock_response));

    return promise;
}

}

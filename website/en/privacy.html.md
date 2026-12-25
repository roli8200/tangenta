# Privacy – TANGENTA

> What TANGENTA sends over the internet: the check for new versions, which you can switch off, and features that use online services only when you ask for them.

URL: https://tangenta.ch/en/privacy.html

Privacy

# What TANGENTA  sends online.

TANGENTA works on your computer. It collects no usage data, sends no crash reports and contains no advertising or analytics. Your documents stay on your computer unless you open or save them on a server or let an AI work with them.

**01** / By itself

## Only the check for new versions, and only if you agree.

If you agree, TANGENTA asks GitHub (api.github.com) for the latest version a few seconds after each start. GitHub receives the TANGENTA version number and, as with any connection, your IP address and your system language; nothing else. If a newer version is out, TANGENTA lets you know.

The Windows setup asks for your choice; on other systems TANGENTA asks once after the first start. Until you answer, it does not check. You can change the choice under **Tools › Options › Workspace › General** (**Check for new versions at startup**). **Help › Check for New Version …** always lets you check by hand. On Windows with a graphics card, the setup also downloads DirectML.dll from nuget.org during installation.

**02** / Only when you ask

## Everything else is up to you.

| Feature | Trigger | Service | What is sent |
|---|---|---|---|
| AI models in the setup | Windows setup with “Typical installation” or your choice under “Custom installation”; silent installs too, unless `MODELS=None`. The offline setup downloads nothing. | github.com, huggingface.co | requests for the model files, setup version |
| Modifying the setup | “Modify” in the Windows settings when the setup file is missing: “Download” button | github.com or the address set during installation | request for the setup file |
| AI models in the program | your confirmation or a download button | github.com, huggingface.co | requests for the model files |
| AI assistant and image AI | your question or a button (translate; enhance, extend, generate or cut out images), only with an account you have set up yourself | the provider of that account: Anthropic, OpenAI, Google Gemini, DeepSeek or your own server (Ollama, LiteLLM) | your instruction, the parts of the document it needs (texts, structure, pages or image parts as pictures), your key |
| Claude via your subscription | as above | Anthropic, via the Claude Code program on your computer; TANGENTA itself only opens an interface on your own computer | as above |
| AI web search | The AI searches the web while working on your question. | your search engine (your own SearXNG server or Brave Search with your key), the public web pages the AI opens | search terms, page requests |
| Image search | your search and scrolling for more | Wikimedia Commons, Openverse, Icons8; with your key Pixabay, Unsplash, Pexels, Adobe Stock, Getty Images/iStock, Magnific/Flaticon | search term, language, your key if any; requests for the previews and the chosen image; for Unsplash the required download notice |
| Materials and HDRIs (3D) | “More Materials …” or “More HDRIs …” | ambientCG, Poly Haven | requests for the catalogue and the chosen files; search term to ambientCG only |
| Open from address | “Open from address …” or a `tangenta:` link | the server you name (WebDAV, e.g. ThurWiki or SharePoint) | the document and your sign-in; while it is open, TANGENTA renews the lock every 20 minutes |
| Links | a click on a link, e.g. “TANGENTA on the Web”, “Tutorial videos” or a font source | your browser (tangenta.ch, YouTube, Google Fonts and others) | like any page you open in the browser |
| Send feedback | “Help › Send feedback …” and your click on “Send” | tangenta.ch (InterSoft Networks) | type and text of the message, your e-mail address if you enter one; with the tick, version, build number, operating system, interface language and perspective |

TANGENTA stores keys and passwords only on your computer and sends them only to the service they belong to; on Windows, server passwords are kept in the Windows Credential Manager. The MCP interface for other AI programs is switched off, and even when switched on it can only be reached from your own computer.

**03** / Services

## Privacy policies of the services.

What a service does with the data it receives is governed by its own privacy policy:

- [GitHub](https://docs.github.com/en/site-policy/privacy-policies/github-general-privacy-statement)
- [Hugging Face](https://huggingface.co/privacy)
- [Anthropic (Claude)](https://www.anthropic.com/legal/privacy)
- [OpenAI](https://openai.com/policies/privacy-policy/)
- [Google (Gemini, YouTube)](https://policies.google.com/privacy)
- [DeepSeek](https://cdn.deepseek.com/policies/en-US/deepseek-privacy-policy.html)
- [Brave Search](https://search.brave.com/help/privacy-policy)
- [Wikimedia Commons](https://foundation.wikimedia.org/wiki/Policy:Privacy_policy)
- [Openverse](https://openverse.org/privacy)
- [Icons8](https://icons8.com/privacy-policy)
- [Pixabay](https://pixabay.com/service/privacy/)
- [Unsplash](https://unsplash.com/privacy)
- [Pexels](https://www.pexels.com/privacy-policy/)
- [Adobe Stock](https://www.adobe.com/privacy/policy.html)
- [Getty Images, iStock](https://www.gettyimages.com/company/privacy-policy)
- [Magnific, Flaticon](https://www.magnific.com/legal/privacy)
- [ambientCG](https://docs.ambientcg.com/legal/)
- [Poly Haven](https://polyhaven.com/privacy)

**04** / This website

## And tangenta.ch?

The pages set no cookies and load no third-party scripts or fonts. Where a page shows a video, the player comes from YouTube; YouTube (Google) then receives your IP address and may set its own cookies.

**05** / Feedback

## When you write to us.

With **Help › Send feedback …** in the program or the [feedback form](https://tangenta.ch/en/feedback.html) on this website you send us a message. What is transmitted: the type (bug, suggestion, praise or question), your text and, if you enter it, your e-mail address. With the tick “Include version, build and Windows version”, the version number, build number, operating system, interface language and perspective are added; the website form sends your browser identification and the page language instead. The dialog and the form show exactly what will be sent before you send it.

We read your message to fix bugs, consider suggestions and reply if you gave an e-mail address. It is sent by e-mail to the TANGENTA team (InterSoft Networks) and also stored as a file on the tangenta.ch server, where it is deleted after 12 months. We do not pass it on to third parties and do not use it for advertising.

Protection against abuse without third-party services: before sending, your computer solves a small computing task (about one second). To keep the service from being flooded, the server accepts at most five messages per hour from one connection; for this it stores a salted hash of your IP address, not the address itself. There is no captcha, no cookies and no third-party script.

**06** / Contact

## Questions?

Publisher: Roland Käser (InterSoft Networks), [intersoft-networks.ch](https://intersoft-networks.ch). Ask questions about TANGENTA on [GitHub](https://github.com/roli8200/tangenta/issues); posts there are public. To reach us privately, use the [feedback form](https://tangenta.ch/en/feedback.html).

Last updated: 18 December 2026

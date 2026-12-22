# Zex AI Agent

By Paras Sharma, Zex Studio.

Zex Engine ke editor mein "Zex AI" dock panel. Apni custom API key
daalo, AI se chat karo, aur jawab ke code block se `.zx` script save karo.

## Kaise chalu karein

1. Project Settings → Plugins mein **Zex AI Agent** enable karo.
2. Right side dock mein **Zex AI** panel khulega.
3. Apni API key bharo. Endpoint default OpenAI-compatible hai
   (`https://api.openai.com/v1/chat/completions`), chaaho to badal sakte
   ho. Model naam bhi apna wala daal sakte ho.
4. **Settings Save Karo** dabao. Key sirf local config (`user://`) mein
   save hoti hai — project files mein nahi, code mein hardcode nahi,
   aur kabhi print/log nahi hoti.
5. Message likho, **Bhejo** dabao. Jawab panel mein dikhega.
6. Jawab mein code block ho to **.zx Script Save Karo** se `.zx` file
   project mein save ho jayegi.

## Sach baat

Ye chat + script madad hai. AI poora engine khud nahi chalata, scene
khud nahi badalta — tum baat karte ho, script save karte ho, phir use
apne project mein lagate ho.

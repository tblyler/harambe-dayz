// Discord webhook posting via the engine's RestApi. Server only.

class HarambeDiscordAllowedMentions
{
	// Empty list: never ping anyone, even if a player is named "@everyone".
	ref array<string> parse = new array<string>();
}

class HarambeDiscordPayload
{
	string username = "Harambe";
	string content;
	ref HarambeDiscordAllowedMentions allowed_mentions = new HarambeDiscordAllowedMentions();
}

class HarambeDiscordCallback: RestCallback
{
	override void OnError(int errorCode)
	{
		Print("[Harambe] Discord webhook error: " + errorCode);
	}

	override void OnTimeout()
	{
		Print("[Harambe] Discord webhook timed out");
	}
}

class HarambeDiscord
{
	protected static const string WEBHOOK_PATH = "/api/webhooks/";
	protected static const string MARKDOWN_CHARS = "\\*_~`|>#[]()<-:@";
	protected static ref HarambeDiscordCallback s_Callback;

	// Escapes Discord markdown in player-chosen text (names), so a name like
	// "[free nitro](https://...)" shows as plain text instead of a link.
	static string Escape(string text)
	{
		string result = "";
		for (int i = 0; i < text.Length(); i++)
		{
			string c = text.Get(i);
			if (MARKDOWN_CHARS.Contains(c))
				result += "\\";
			result += c;
		}
		return result;
	}

	static void Post(string webhookUrl, string message)
	{
		if (webhookUrl == "" || message == "")
			return;

		HarambeDiscordPayload payload = new HarambeDiscordPayload();
		payload.content = message;

		string json;
		JsonSerializer serializer = new JsonSerializer();
		if (!serializer.WriteToString(payload, false, json))
		{
			Print("[Harambe] Could not serialize Discord payload");
			return;
		}

		RestApi api = GetRestApi();
		if (!api)
			api = CreateRestApi();
		if (!api)
		{
			Print("[Harambe] RestApi unavailable, cannot post to Discord");
			return;
		}

		// The RestContext must be the base URL and the id/token the route. Splitting at
		// /api/webhooks/ also handles discordapp.com, ptb. and canary. hosts.
		// (Same approach as ZenDiscordAPI.)
		int idx = webhookUrl.IndexOf(WEBHOOK_PATH);
		if (idx < 0)
		{
			Print("[Harambe] Invalid Discord webhook URL (expected .../api/webhooks/<id>/<token>)");
			return;
		}
		int baseEnd = idx + WEBHOOK_PATH.Length();
		string baseUrl = webhookUrl.Substring(0, baseEnd);
		string route = webhookUrl.Substring(baseEnd, webhookUrl.Length() - baseEnd);

		if (!s_Callback)
			s_Callback = new HarambeDiscordCallback();

		RestContext ctx = api.GetRestContext(baseUrl);
		ctx.SetHeader("application/json");
		ctx.POST(s_Callback, route, json);
	}
}

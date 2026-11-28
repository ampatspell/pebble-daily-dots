type State = {
  start: string; // in `new Date().toJSON()` format
};

// for now this is mock. later it will change
class API {
  private state: State;

  constructor() {
    this.state = {
      start: '2026-11-28T11:14:22.154Z'
    };
  }

  async loadState() {
    return this.state;
  }

  async updateState(next: State) {
    this.state = next;
  }
}

const api = new API();

const REFRESH_MS = 15 * 60 * 1000;

async function sendState() {
  try {
    const state = await api.loadState();
    await PebbleTS.sendAppMessage({
      start: Math.floor(Date.parse(state.start) / 1000), // Unix seconds
    });
    console.log("sendState succeeded");
  } catch (e) {
    console.log("sendState failed: " + JSON.stringify(e));
  }
}

Pebble.addEventListener("ready", () => {
  sendState();
  setInterval(() => sendState(), REFRESH_MS);
});

// The watch asks for state when it (re)starts, in case JS was already running and missed it.
Pebble.addEventListener("appmessage", (e) => {
  if (e.payload.requestState !== undefined) {
    sendState();
  }
});

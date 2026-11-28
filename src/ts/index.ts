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
    return {
      start: Math.floor(Date.parse(this.state.start) / 1000) // Unix seconds
    }
  }

  async updateState(next: State) {
    this.state = next;
  }
}

const api = new API();

async function sendMessage(cb: () => Promise<Record<string,unknown>>) {
  let message: Record<string, unknown>;
  try {
    message = await cb();
  } catch (e) {
    console.log("sendMessage prepare failed", JSON.stringify(e));
    return;
  }
  try {
    await PebbleTS.sendAppMessage(message);
    console.log("sendMessage succeeded", message);
  } catch (e) {
    console.log("sendMessage failed", message, JSON.stringify(e));
  }
}

async function sendStart() {
  await sendMessage(async () => {
    const state = await api.loadState();
    return {
      start: state.start,
    }
  })
}

Pebble.addEventListener("ready", () => {
  sendStart();
});

// The watch asks for state when it (re)starts, in case JS was already running and missed it.
Pebble.addEventListener("appmessage", (e) => {
  if (e.payload.requestStart !== undefined) {
    sendStart();
  }
});

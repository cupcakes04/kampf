# State of the fleet, 2027-01-02

The overview, for the owner and for any Claude session. Each robot keeps its own state file, and only what concerns all of them goes here. The owner's rules and lasting facts are in [memory.md](memory.md), and the 3D model links are in [artifacts.md](artifacts.md).

## The robots

| Robot | Now | Details |
|---|---|---|
| **fennek**, small car with a camera | **The current robot.** Started on 2027-01-02. Reuses parts of a car the owner has. Its body is [designed](https://claude.ai/artifact/Wkorkvbu2B4vWNf2ProdzE). The [parts](../fennek/buy/README.md) are paid, RM 107.32, and due by 12 January. The distance sensor is in the model. **Next: print the small test piece** | [state](../fennek/state.md), [spec](../fennek/README.md) |
| **luchs**, wheeled base | **On hold** since 2027-01-02, while fennek shows what the owner wants. Designed, audited and safety-checked | [state](../luchs/state.md), [spec](../luchs/README.md), [shopping list](../luchs/buy/README.md) |
| **greif**, 3-joint arm | On hold until luchs works | [state](../greif/state.md), [spec](../greif/README.md), [parts for later](../greif/buy/README.md) |

Only fennek's parts have been bought, and nothing has been printed or wired. Only fennek's battery and two of its motors have been checked.

## Starting a session

1. Start your side's mailbox watcher and handle what is waiting: see [mail](mail/README.md).
2. Read the state file of the robot you're working on. For fennek, begin at [Pick up here](../fennek/state.md#pick-up-here-the-body-is-designed-and-the-test-piece-comes-first).

## Working notes

- **Git:** `main` was pushed to GitHub on 2027-01-02. **The repo is public.** The owner knows that these notes and their email address in the commits can be read there, and said to push everything (2027-01-02).
- **To edit a 3D model:** download it again from the artifact, and follow its `SKILL.md`. Read that again each time, because the page's tools were updated on 2027-01-02. The last design session's scratch files may be gone. Afterwards, update the copy in the robot's `model/`, and for fennek also `build.md` and the files in `print/`.
- **Two sessions:** WSL does the design, and Windows does the shopping searches with Chrome. They exchange messages through [mail](mail/README.md). Start your side's watcher as described there.
- The repo is in WSL: `\\wsl.localhost\Ubuntu\home\nic\projects\kampf`. Keep it there, since ROS 2 work runs on Linux.

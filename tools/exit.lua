-- Quit through the game's own Exit to DOS. In runner/:
--     WORMS_SCRIPT=../tools/exit.lua ./wormsn
assert(worms.wait_open("back1", 90, 0), "the game did not load BACK1")
worms.wait(5)
worms.pos(512, 613)
worms.wait(4)
worms.click()
worms.wait(3)
worms.pos(478, 512)
worms.wait(3)
worms.click()

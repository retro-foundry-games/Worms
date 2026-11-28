-- From a fresh start into a match, two teams. In runner/:
--     WORMS_SCRIPT=../tools/match.lua ./wormsn
-- The game keeps running when the script ends. Loading is waited for by the
-- files it opens; the screens that open none are given fixed times.
local function loaded(mark)
    assert(worms.wait_open("back1", 90, mark), "the game did not load BACK1")
    worms.wait(5)               -- the fade in
end

local function click_at(x, y)
    worms.pos(x, y)             -- an offset from (512,512), where the game keeps it
    worms.wait(4)
    worms.click()
end

loaded(0)
worms.click()                   -- PLAY GAME, under the pointer
worms.wait(5)
click_at(252, 414)              -- two teams
worms.wait(4)
click_at(512, 523)
worms.wait(4)
local mark = worms.open_count()
click_at(680, 597)              -- START
loaded(mark)                    -- the landscape preview
worms.click()                   -- LEFT = PLAY
worms.wait(5)
print("in a match at " .. math.floor(worms.time()) .. " s")

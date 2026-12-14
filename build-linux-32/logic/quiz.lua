local function draw_header()
    screen_print(2, 0, "Computer Trivia Quiz (1991) - TUI Edition")
    screen_print(2, 1, "========================================")
end

local function draw_wrapped(x, y, text, max_bytes)
    local line = ""
    local cur_y = y
    for word in text:gmatch("%S+") do
        if #line + #word + 1 > max_bytes and #line > 0 then
            screen_print(x, cur_y, line)
            cur_y = cur_y + 1
            line = word
        else
            if #line > 0 then line = line .. " " end
            line = line .. word
        end
    end
    if #line > 0 then screen_print(x, cur_y, line) end
    return cur_y
end

local function draw_question(q_idx, player_idx)
    screen_clear()
    draw_header()
    
    screen_print(2, 3, string.format("Question for Player %d", player_idx + 1))
    
    -- Рамка 76x18
    screen_box(2, 4, 76, 18)
    
    local q_text = get_question_text(q_idx)
    local cur_y = draw_wrapped(4, 5, q_text, 70)
    
    for i = 0, 4 do
        local letter = string.char(65 + i) -- A, B, C, D, E
        local opt = get_option(q_idx, i)
        screen_print(4, cur_y + 2 + i * 2, string.format("[%s] %s", letter, opt))
    end
    
    screen_print(2, 23, "Press A, B, C, D or E to answer. ESC to exit.")
    screen_render()
end

local function show_result(correct)
    screen_box(2, 19, 40, 3)
    if correct then
        screen_print(4, 20, "CORRECT !!!!")
    else
        screen_print(4, 20, "SORRY THAT'S WRONG !!!!")
    end
    screen_render()
    getch()
end

local function play_quiz()
    local path = "data/questions.txt"
    -- Если запущено в вебе, используем абсолютный путь
    if platform_is_web then path = "/data/questions.txt" end

    if not load_questions(path) then
        if not load_questions("/data/questions.txt") then
            screen_clear()
            screen_print(2, 2, "Error loading questions!")
            screen_render()
            return
        end
    end

    math.randomseed(os.time())

    local qcount = get_question_count()
    local players = get_player_count()
    local total_rounds = 20

    local used_questions = {}
    local available = qcount

    for r = 1, total_rounds do
        for p = 0, players - 1 do
            -- Поиск случайного неиспользованного вопроса
            local q_idx = math.random(0, qcount - 1)
            while used_questions[q_idx] do
                q_idx = math.random(0, qcount - 1)
            end
            
            used_questions[q_idx] = true
            available = available - 1
            
            if available <= 0 then
                used_questions = {}
                available = qcount
            end

            draw_question(q_idx, p)
            
            local answer_idx = -1
            while answer_idx == -1 do
                local key = getch()
                if key == 27 then return end -- ESC
                if key >= 97 and key <= 101 then key = key - 32 end -- to upper
                if key >= 65 and key <= 69 then -- A-E
                    answer_idx = key - 65
                end
            end
            
            local correct = submit_answer(p, q_idx, answer_idx)
            if correct then
                play_sound(true)
                show_result(true)
            else
                play_sound(false)
                show_result(false)
            end
        end
    end

    -- Результаты
    screen_clear()
    draw_header()
    screen_print(2, 4, "=== FINAL RESULTS ===")
    local best_score = -1
    local best_player = -1
    for p = 0, players - 1 do
        local s = get_score(p)
        screen_print(4, 6 + p, string.format("Player %d: %d correct", p + 1, s))
        if s > best_score then
            best_score = s
            best_player = p
        end
    end
    if players > 1 then
        screen_print(2, 12, string.format("WINNER: Player %d with %d correct answers!", best_player + 1, best_score))
    end
    screen_print(2, 20, "Press any key to exit...")
    screen_render()
    getch()
end

function main()
    play_quiz()
end
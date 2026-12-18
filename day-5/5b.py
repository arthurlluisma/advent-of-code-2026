import sys
sys.setrecursionlimit(9999)


s = ""
with open("5.txt", "r", encoding="utf-8") as file:
    s = file.read()

l = s.split()
for i in range(len(l)):
    l[i] = l[i][1:-1]

ans = set()
def brute(lst, depth, curr_string):
    global ans

    if int(curr_string) in ans:
        return

    if depth > 0:
        ans.add(int(curr_string))
    
    for i in range(len(lst)):
        if lst[i] == "oct": # oct
            new_curr_string = f"{int(curr_string):o}"
            if len(new_curr_string) <= 4:
                brute(lst, depth+1, f"{int(curr_string):o}")

        elif lst[i] == "bksp": # bksp
            if (len(curr_string) == 1):
                brute(lst, depth+1, "0")
            else:
                brute(lst, depth+1, curr_string[:-1])

        elif len(lst[i]) == 1: # A
            if curr_string == "0":
                brute(lst, depth+1, lst[i])
            else:
                new_curr_string = curr_string+lst[i]
                if len(new_curr_string) <= 4:
                    brute(lst, depth+1, curr_string+lst[i])

        elif lst[i][0] == "*": # *
            num = int(lst[i][1:])
            new_curr_string = f"{int(curr_string) * num}"
            if len(new_curr_string) <= 4:
                brute(lst, depth+1, new_curr_string)

        elif lst[i][0] == "/": # /
            num = int(lst[i][1:])
            new_curr_string = f"{int(curr_string) // num}"
            if len(new_curr_string) <= 4:
                brute(lst, depth+1, new_curr_string)

        else: # ->
            curr_string_lst = list(curr_string)
            for j in range(len(curr_string)):
                if (curr_string[j] == lst[i][0]):
                    curr_string_lst[j] = lst[i][3]
            brute(lst, depth+1, "".join(curr_string_lst))
            

brute(l, 0, "0")

tot = 0
for num in ans:
    tot += num

print(tot)

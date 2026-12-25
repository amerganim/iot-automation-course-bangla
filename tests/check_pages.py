"""Check all course pages: links, pictures, Bangla parts and lab folders.

Run:  python tests/check_pages.py
"""
import pathlib
import re
import sys
import xml.etree.ElementTree as ET

ROOT = pathlib.Path(__file__).resolve().parent.parent
LINK = re.compile(r"!?\[[^\]]*\]\(([^)\s]+)(?:\s+\"[^\"]*\")?\)")
HTML_LINK = re.compile(r"(?:src|href)=\"([^\"]+)\"")
problems = []


def without_code(text):
    """Remove code blocks and `inline code`. Links inside code are not real links."""
    text = re.sub(r"^```.*?^```", "", text, flags=re.S | re.M)
    return re.sub(r"`[^`\n]*`", "", text)


def anchors(text):
    """Make the same #names that GitHub makes from headings."""
    names, seen = set(), {}
    for title in re.findall(r"^#{1,6}\s+(.+?)\s*$", re.sub(r"^```.*?^```", "", text, flags=re.S | re.M), re.M):
        title = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", title).replace("`", "")
        name = re.sub(r"[^\w\- ]", "", title.lower()).replace(" ", "-")
        count = seen.get(name, 0)
        seen[name] = count + 1
        names.add(name if count == 0 else f"{name}-{count}")
    return names


def check_links(page, text):
    clean = without_code(text)
    for target in LINK.findall(clean) + HTML_LINK.findall(clean):
        if re.match(r"^[a-z]+:", target):          # http:, https:, mailto:
            continue
        path, _, anchor = target.partition("#")
        goal = (page.parent / path).resolve() if path else page
        if not goal.exists():
            problems.append(f"{page.relative_to(ROOT)}: broken link {target}")
        elif anchor and goal.suffix == ".md" and anchor not in anchors(goal.read_text(encoding="utf-8")):
            problems.append(f"{page.relative_to(ROOT)}: no heading for {target}")


def check_lists(page, text):
    """Find lines that GitHub would join with the line before."""
    before, code = "", False
    for number, line in enumerate(text.split("\n"), 1):
        if line.lstrip("> ").startswith("```"):
            code = not code
        body, old = line.lstrip("> "), before.lstrip("> ")
        same = line.startswith(">") == before.startswith(">")
        if not code and body and old and same:
            place = f"{page.relative_to(ROOT)}:{number}"
            old_is_item = re.match(r"([-*]|[0-9]+\.) ", old)
            if re.match(r"[০-৯]+\. ", body) and (old_is_item or not before.endswith("  ")):
                problems.append(f"{place}: put two spaces at the end of the line before")
            elif old_is_item and not re.match(r"([-*]|[0-9]+\.) |[|#<!`]", body) and not re.match(r"(> )?\s{2,}", line):
                problems.append(f"{place}: put an empty line after the list")
        before = line


def check_page(page):
    text = page.read_text(encoding="utf-8")
    name = page.relative_to(ROOT)
    check_links(page, text)
    check_lists(page, text)

    if len(re.findall(r"^```", text, re.M)) % 2:
        problems.append(f"{name}: a code block is not closed")
    if text.count("<details>") != text.count("</details>"):
        problems.append(f"{name}: a hidden answer is not closed")
    if not re.search(r"[\u0980-\u09FF]", text):
        problems.append(f"{name}: no Bangla text")
    if page.name.startswith("class-"):             # every topic needs its Bangla part
        for part in re.split(r"^## ", text, flags=re.M)[1:]:
            title = part.splitlines()[0]
            if re.match(r"\d", title) and "> **বাংলা" not in part:
                problems.append(f"{name}: no Bangla part in \"{title}\"")
    return text


def main():
    pages = [p for p in sorted(ROOT.rglob("*.md")) if ".git" not in p.parts]
    everything = "\n".join(check_page(page) for page in pages)

    for sketch in sorted(ROOT.glob("week-*/**/*.ino")):
        if len(pages) > 10 and sketch.parent.name not in everything:
            problems.append(f"no page talks about the lab {sketch.parent.name}")
    for picture in sorted(ROOT.rglob("*.svg")):
        try:
            ET.parse(picture)
        except ET.ParseError as error:
            problems.append(f"{picture.relative_to(ROOT)}: bad picture file ({error})")

    for problem in problems:
        print("PROBLEM", problem)
    print(f"{len(pages)} pages checked, {len(problems)} problems")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()

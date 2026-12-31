"""매주 LeetCode 3문제 + 백준 3문제를 GitHub 이슈로 올린다.

leetcode_locked.txt 에 있는 잠긴(프리미엄) 문제는 건너뛰고 다음 문제로 채운다.
이미 이슈에 올라간 링크도 건너뛰므로 진행 상황을 따로 저장하지 않는다.
DRY_RUN=true 이면 이슈를 만들지 않고 내용만 출력한다.
"""
import json
import os
import re
import urllib.request
from datetime import datetime, timedelta, timezone
from pathlib import Path

PER_SITE = 3
KST = timezone(timedelta(hours=9))
HERE = Path(__file__).resolve().parent
API = f"https://api.github.com/repos/{os.environ['GITHUB_REPOSITORY']}/issues"
TRUSTED = {"OWNER", "MEMBER", "COLLABORATOR"}


def request(url, payload=None):
    headers = {"Accept": "application/vnd.github+json", "User-Agent": "weekly-problems"}
    if os.environ.get("GITHUB_TOKEN"):
        headers["Authorization"] = f"Bearer {os.environ['GITHUB_TOKEN']}"
    data = json.dumps(payload).encode() if payload else None
    with urllib.request.urlopen(urllib.request.Request(url, data, headers), timeout=30) as res:
        return json.load(res)


def fetch_issues():
    issues, page = [], 1
    while True:
        batch = request(f"{API}?state=all&per_page=100&page={page}")
        issues += [
            i for i in batch
            if "pull_request" not in i
            and (i["author_association"] in TRUSTED or i["user"]["login"] == "github-actions[bot]")
        ]
        if len(batch) < 100:
            return issues
        page += 1


def problem_keys(text):
    """링크 표기(www, /description 등)가 달라도 같은 문제로 인식한다."""
    keys = {("leetcode", s) for s in re.findall(r"leetcode\.com/problems/([\w-]+)", text)}
    return keys | {("baekjoon", n) for n in re.findall(r"acmicpc\.net/problem/(\d+)", text)}


def pick(filename, skip):
    links = (HERE / filename).read_text().split()
    return [link for link in links if not problem_keys(link) & skip][:PER_SITE]


def already_posted(issues, monday):
    for issue in issues:
        m = re.match(r"\s*(\d+)/(\d+)\s*~", issue["title"])
        created = datetime.fromisoformat(issue["created_at"].replace("Z", "+00:00")).astimezone(KST)
        if (m and (int(m[1]), int(m[2])) == (monday.month, monday.day)
                and abs((created.date() - monday).days) < 30):
            return issue
    return None


def main():
    today = datetime.now(KST).date()
    monday = today - timedelta(days=today.weekday())
    end = monday + timedelta(days=7)
    title = f"{monday.month}/{monday.day} ~ {end.month}/{end.day} 알고리즘 문제"

    issues = fetch_issues()
    existing = already_posted(issues, monday)
    if existing:
        print(f"이번 주 이슈가 이미 있습니다: #{existing['number']} {existing['title']}")
        return

    posted = problem_keys("\n".join(i["body"] or "" for i in issues))
    locked = problem_keys((HERE / "leetcode_locked.txt").read_text())
    leetcode, baekjoon = pick("leetcode.txt", posted | locked), pick("baekjoon.txt", posted)
    sections = []
    if leetcode:
        sections.append("\n".join(leetcode))
    if baekjoon:
        sections.append("\n".join(["백준", *baekjoon]))
    if not sections:
        print("목록의 문제를 모두 올렸습니다.")
        return
    body = "\n\n".join(sections)

    print(f"제목: {title}\n\n{body}")
    if os.environ.get("DRY_RUN") == "true":
        print("\n(DRY_RUN: 이슈를 만들지 않았습니다)")
        return
    print("\n생성됨:", request(API, {"title": title, "body": body})["html_url"])


if __name__ == "__main__":
    main()

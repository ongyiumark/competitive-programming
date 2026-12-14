"""Unit tests for update_links.py API fetching logic."""

import unittest
from unittest.mock import MagicMock, patch

from update_links import (
  REQUEST_TIMEOUT,
  USER_AGENT,
  get_codeforces_contest_details,
)


class TestUpdateLinks(unittest.TestCase):

  @patch("update_links.requests.get")
  def test_get_codeforces_contest_details_no_extra_params(self, mock_get):
    mock_response = MagicMock()
    mock_response.status_code = 200
    mock_response.json.return_value = {
      "status": "OK",
      "result": {
        "contest": {"id": 2295, "name": "Codeforces Round (Div. 3)"},
        "problems": [
          {"index": "A", "name": "Problem A"},
          {"index": "B", "name": "Problem B"},
        ],
        "rows": [],
      },
    }
    mock_get.return_value = mock_response

    contest = get_codeforces_contest_details("2295")

    mock_get.assert_called_once_with(
      "https://codeforces.com/api/contest.standings?contestId=2295",
      headers={"User-Agent": USER_AGENT},
      timeout=REQUEST_TIMEOUT,
    )
    self.assertEqual(contest.contest_code, "CFC2295")
    self.assertEqual(contest.contest_name, "Codeforces Round (Div. 3)")
    self.assertEqual(len(contest.tasks), 2)
    self.assertEqual(contest.tasks[0].task_code, "A")
    self.assertEqual(contest.tasks[0].task_name, "Problem A")
    self.assertEqual(contest.tasks[0].task_link, "/contest/2295/problem/A")

  @patch("update_links.requests.get")
  def test_get_codeforces_contest_details_http_error(self, mock_get):
    mock_response = MagicMock()
    mock_response.status_code = 400
    mock_response.json.return_value = {
      "status": "FAILED",
      "comment": "contestId: Contest not found",
    }
    mock_get.return_value = mock_response

    with self.assertRaisesRegex(
      RuntimeError,
      r"Failed to query Codeforces API for contest 9999 \(HTTP 400 - contestId: Contest not found\)\.",
    ):
      get_codeforces_contest_details("9999")


if __name__ == "__main__":
  unittest.main()

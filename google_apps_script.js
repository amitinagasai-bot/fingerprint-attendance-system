function doPost(e) {
  var ss = SpreadsheetApp.getActiveSpreadsheet();
  var d = JSON.parse(e.postData.contents);

  // 1. Log every event
  var log = ss.getSheetByName("Log") || ss.insertSheet("Log");
  log.appendRow([new Date(), d.id, d.name, d.status]);

  // 2. Update the person's row in Attendance
  var att = ss.getSheetByName("Attendance");
  var rows = att.getDataRange().getValues();
  var found = false;
  for (var i = 1; i < rows.length; i++) {
    if (String(rows[i][0]) === String(d.id)) {
      att.getRange(i + 1, 3).setValue(d.status);
      att.getRange(i + 1, 4).setValue(d.status === "PRESENT" ? new Date() : "");
      found = true;
      break;
    }
  }
  if (!found) {
    att.appendRow([d.id, d.name, d.status, d.status === "PRESENT" ? new Date() : ""]);
  }
  return ContentService.createTextOutput("OK");
}

// Run this manually to start a new session (sets everyone to ABSENT)
function resetSession() {
  var att = SpreadsheetApp.getActiveSpreadsheet().getSheetByName("Attendance");
  var n = att.getLastRow() - 1;
  if (n > 0) {
    att.getRange(2, 3, n, 1).setValue("ABSENT");
    att.getRange(2, 4, n, 1).clearContent();
  }
}
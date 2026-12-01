"use strict";

const groupPattern = /^М3О-\d{3}БВ-\d{2}$/u;
const phonePattern = /^\+7 \(\d{3}\) \d{3}-\d{2}-\d{2}$/;
const emailPattern = /^[^\s@]+@[^\s@]+\.[^\s@]+$/;
const datePattern = /^\d{4}-\d{2}-\d{2}$/;
const uriPattern = /^(https?):\/\/([a-z0-9.-]+)(?::(\d+))?(\/[^?#\s]*)?(\?[^#\s]*)?(#[^\s]*)?$/i;
const sample = "https://example.org:8443/api/v1/student-profile?id=304&group=%D0%9C3%D0%9E-304%D0%91%D0%92-26#results";
const labels = ["Схема", "Хост", "Порт", "Путь", "Запрос", "Фрагмент"];

function checkDate(value) {
  if (!datePattern.test(value)) return "используйте формат YYYY-MM-DD";
  const date = new Date(value + "T00:00:00Z");
  if (value.startsWith("0000") || Number.isNaN(date.getTime()) ||
      date.toISOString().slice(0, 10) !== value) {
    return "такой календарной даты нет";
  }
  return "";
}

function parseHttpUrl(value) {
  if (!/^https?:\/\/[^\s/\\?#]/i.test(value) || /[\s\\]|%(?![0-9a-f]{2})/i.test(value)) {
    throw new Error("укажите абсолютный HTTP(S) URI с корректными %HH");
  }
  return new URL(value);
}

function formatParts(parts) {
  return parts.map((part, index) => labels[index] + ": " + (part || "—")).join("\n");
}

function showUri(value, url) {
  const match = uriPattern.exec(value);
  const regexView = match ? formatParts(match.slice(1)) : "Вне учебного шаблона";
  const parsedView = formatParts([
    url.protocol.slice(0, -1), url.hostname, url.port, url.pathname, url.search, url.hash
  ]);
  const parameters = [...url.searchParams].map(([key, val]) => key + " = " + val);
  document.querySelector("#uri-results").textContent =
    "Учебная регулярка\n" + regexView + "\n\nURL\n" + parsedView +
    (parameters.length ? "\n\nПараметры после декодирования\n" + parameters.join("\n") : "");
}

const form = document.querySelector("#validation");
const feedback = document.querySelector("#feedback");
const uriResults = document.querySelector("#uri-results");
const encodingGroup = "М3О-304БВ-26";
const encoded = encodeURIComponent(encodingGroup);
document.querySelector("#encoding-results").textContent =
  [encodingGroup, encoded, decodeURIComponent(encoded)].join("\n");
form.elements.uri.value = sample;
showUri(sample, parseHttpUrl(sample));

form.addEventListener("submit", (event) => {
  event.preventDefault();
  const fields = form.elements;
  const errors = [];
  if (!fields.fullName.value.trim()) errors.push("ФИО должно быть заполнено");
  if (!groupPattern.test(fields.group.value)) errors.push("Группа — формат М3О-304БВ-26 с кириллицей");
  if (!phonePattern.test(fields.phone.value)) errors.push("Телефон — формат +7 (999) 123-45-67");
  if (!emailPattern.test(fields.email.value)) errors.push("E-mail — формат name@example.org");
  const dateError = checkDate(fields.date.value);
  if (dateError) errors.push("Дата — " + dateError);

  try {
    const value = fields.uri.value;
    showUri(value, parseHttpUrl(value));
  } catch {
    uriResults.textContent = "Разбор недоступен для этого значения.";
    errors.push("URI — укажите абсолютный HTTP(S) адрес с действительным хостом и портом");
  }
  feedback.textContent = errors.length ? errors.join(". ") + "." : "Все поля прошли проверку.";
});

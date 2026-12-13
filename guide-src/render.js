const { chromium } = require('playwright');
(async () => {
  const [,, input, output] = process.argv;
  const browser = await chromium.launch();
  const page = await browser.newPage();
  await page.goto('file://' + input, { waitUntil: 'load' });
  await page.evaluate(() => document.fonts.ready);
  await page.emulateMedia({ media: 'print' });
  await page.setViewportSize({ width: 694, height: 1000 }); // ~A4 content width at 96 dpi (184 mm)
  const bad = await page.evaluate(() => [...document.querySelectorAll('pre, table, svg')]
    .filter(e => e.scrollWidth > e.clientWidth + 1 || e.getBoundingClientRect().width > 696)
    .map(e => e.tagName + ': ' + (e.textContent || '').trim().split('\n')[0].slice(0, 70) + ` (${e.scrollWidth} > ${e.clientWidth})`));
  console.log(bad.length ? 'OVERFLOW:\n  ' + bad.join('\n  ') : 'overflow check: none');
  await page.pdf({
    path: output, format: 'A4', printBackground: true, preferCSSPageSize: true,
    displayHeaderFooter: true,
    headerTemplate: '<div></div>',
    footerTemplate: `<div style="width:100%; font-family: 'Liberation Sans', 'DejaVu Sans', sans-serif; font-size:7px; color:#777; padding: 0 13mm; display:flex; justify-content:space-between;">
      <span>DCN Lab Internal (CSL56) &middot; Survival guide &middot; 5th sem CSE, Section B</span>
      <span>page <span class="pageNumber"></span> / <span class="totalPages"></span></span></div>`,
    margin: { top: '13mm', bottom: '15mm', left: '13mm', right: '13mm' },
  });
  await browser.close();
  console.log('PDF written:', output);
})();

window.addEventListener('load', () => {
  //const pres = document.getElementsByTagName('pre');
  const pres = document.querySelectorAll('pre:not(.plain)');
  for (const pre of pres) {
    pre.classList.add('prettyprint');
  }
  if (pres.length) {
    PR.prettyPrint();
  }
});
